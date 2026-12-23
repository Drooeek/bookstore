#pragma once

#include <string>
#include <fstream>
#include <vector>

#include "LRUCache.hpp"

template<class Key, class Value, class Tag = char>
class UnrolledMap {
private:
    // === 容量与合并阈值 ===
    static constexpr long long BLOCK_CAPACITY = 64;
    static constexpr long long NULL_BLOCK = -1;
    static constexpr long long MERGE_LIMIT = BLOCK_CAPACITY * 3 / 4;

    // === 块主体缓存容量 ===
    static constexpr long long BLOCK_CACHE_CAPACITY = 32;

    // === 有序元素 ===
    struct Entry {
        Key key;
        Value value;
        Tag tag;

        bool operator<(const Entry& o) const {
            if (!(key == o.key)) return key < o.key;
            return tag < o.tag;
        }

        bool operator==(const Entry& o) const {
            return (key == o.key) && (tag == o.tag);
        }
    };

    // === 块头：常驻内存 ===
    struct BlockHeader {
        long long next_block_index;    // 下一块编号
        long long count;               // 块内有效元素数
        Entry max_entry;               // 块内最大键值对
    };

    // === 块主体：整体读写外存（可缓存）===
    struct BlockBody {
        Entry entries[BLOCK_CAPACITY];
    };

    // === 全局元数据 ===
    struct Meta {
        long long head_block_index;        // 首个占用块
        long long free_head_block_index;   // 首个空闲块
        long long block_count;             // 总块数，含空闲块
    };

private:
    // === 文件与运行状态 ===
    std::string header_filename_;
    std::string body_filename_;
    mutable std::fstream header_file_;
    mutable std::fstream body_file_;
    Meta meta_;

    // 块头缓存：启动时读入，析构时写回
    std::vector<BlockHeader> header_cache_;
    // 主体缓存：write-through
    mutable LRUCache<long long, BlockBody> block_cache_;

    // === 块头缓存维护 ===

    void ensureCacheCapacity(long long block_index) {
        if (block_index >= (long long)header_cache_.size()) {
            header_cache_.resize(block_index + 1);
        }
    }

    // === 初始化与持久化 ===

    void initialise() {
        // --- 打开块头文件，不存在则创建 ---
        header_file_.open(header_filename_, std::ios::in | std::ios::out | std::ios::binary);
        if (!header_file_.is_open()) {
            header_file_.clear();
            header_file_.open(header_filename_, std::ios::out | std::ios::binary);
            header_file_.close();
            header_file_.open(header_filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        // --- 打开块主体文件，不存在则创建 ---
        body_file_.open(body_filename_, std::ios::in | std::ios::out | std::ios::binary);
        if (!body_file_.is_open()) {
            body_file_.clear();
            body_file_.open(body_filename_, std::ios::out | std::ios::binary);
            body_file_.close();
            body_file_.open(body_filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        // --- 读取元数据与全部块头 ---
        header_file_.seekg(0, std::ios::end);
        long long header_file_size = header_file_.tellg();

        if (header_file_size == 0) {
            meta_.head_block_index = NULL_BLOCK;
            meta_.block_count = 0;
            meta_.free_head_block_index = NULL_BLOCK;
            header_cache_.clear();
        } else {
            header_file_.clear();
            header_file_.seekg(0, std::ios::beg);
            header_file_.read(reinterpret_cast<char*>(&meta_), sizeof(Meta));

            long long stored_block_count =
                (header_file_size - (long long)sizeof(Meta)) / (long long)sizeof(BlockHeader);

            header_cache_.resize(stored_block_count);
            if (stored_block_count > 0) {
                header_file_.read(reinterpret_cast<char*>(header_cache_.data()),
                                  stored_block_count * sizeof(BlockHeader));
            }
        }
    }

    // 将元数据与全部块头写回文件
    void saveMetaAndAllHeaders() {
        header_file_.clear();
        header_file_.seekp(0, std::ios::beg);
        header_file_.write(reinterpret_cast<const char*>(&meta_), sizeof(Meta));

        if (!header_cache_.empty()) {
            header_file_.write(reinterpret_cast<const char*>(header_cache_.data()),
                               header_cache_.size() * sizeof(BlockHeader));
        }
    }

    // === 块主体读写 ===

    void readBlockBody(long long block_index, BlockBody& out) const {
        // 1) hit：读内存
        if (block_cache_.get(block_index, out)) {
            return;
        }

        // 2) miss：读盘
        long long file_offset = block_index * (long long)sizeof(BlockBody);
        body_file_.clear();
        body_file_.seekg(file_offset, std::ios::beg);
        body_file_.read(reinterpret_cast<char*>(&out), sizeof(BlockBody));

        // 3) 回填缓存
        block_cache_.put(block_index, out);
    }

    void writeBlockBody(long long block_index, const BlockBody& in) {
        // 1) 写盘
        long long file_offset = block_index * (long long)sizeof(BlockBody);
        body_file_.clear();
        body_file_.seekp(file_offset, std::ios::beg);
        body_file_.write(reinterpret_cast<const char*>(&in), sizeof(BlockBody));

        // 2) 回填缓存
        block_cache_.put(block_index, in);
    }

    // === 块分配与回收 ===

    long long allocateBlock(const BlockHeader& header, const BlockBody& body) {
        long long block_index;

        if (meta_.free_head_block_index != NULL_BLOCK) {
            // 复用空闲链头部
            block_index = meta_.free_head_block_index;
            ensureCacheCapacity(block_index);
            meta_.free_head_block_index = header_cache_[block_index].next_block_index;
        } else {
            // 无空闲块，追加到文件末尾
            block_index = meta_.block_count;
            meta_.block_count++;
            ensureCacheCapacity(block_index);
        }

        header_cache_[block_index] = header;
        writeBlockBody(block_index, body);
        return block_index;
    }

    void freeBlock(long long block_index) {
        if (block_index == NULL_BLOCK) return;

        // 缓存中若存在该块，必须清除，避免复用
        block_cache_.erase(block_index);

        // 插入空闲链头部
        header_cache_[block_index].next_block_index = meta_.free_head_block_index;
        header_cache_[block_index].count = 0;
        meta_.free_head_block_index = block_index;
    }

    // === 裂块与合块 ===

    void splitBlock(long long block_index) {
        BlockHeader cur_header = header_cache_[block_index];

        BlockBody cur_body;
        readBlockBody(block_index, cur_body);

        BlockBody new_body;
        long long mid = cur_header.count / 2;
        long long right_count = cur_header.count - mid;

        // 将右半段搬到新块
        for (long long i = 0; i < right_count; ++i) {
            new_body.entries[i] = cur_body.entries[mid + i];
        }

        BlockHeader new_header;
        new_header.count = right_count;
        new_header.next_block_index = cur_header.next_block_index;
        new_header.max_entry = new_body.entries[right_count - 1];

        // 当前块只保留左半段
        cur_header.count = mid;
        cur_header.max_entry = cur_body.entries[mid - 1];

        long long new_block_index = allocateBlock(new_header, new_body);
        cur_header.next_block_index = new_block_index;

        header_cache_[block_index] = cur_header;
        writeBlockBody(block_index, cur_body);
    }

    void mergeBlock(long long block_index) {
        if (block_index == NULL_BLOCK) return;

        BlockHeader cur_header = header_cache_[block_index];
        long long next_block_index = cur_header.next_block_index;
        if (next_block_index == NULL_BLOCK) return;

        BlockHeader next_header = header_cache_[next_block_index];

        // 相邻两块合并后仍未超过阈值
        if (cur_header.count + next_header.count <= MERGE_LIMIT) {
            BlockBody cur_body;
            readBlockBody(block_index, cur_body);

            BlockBody next_body;
            readBlockBody(next_block_index, next_body);

            // 拼接后继块的元素
            for (long long i = 0; i < next_header.count; ++i) {
                cur_body.entries[cur_header.count + i] = next_body.entries[i];
            }

            cur_header.count += next_header.count;
            cur_header.next_block_index = next_header.next_block_index;
            cur_header.max_entry = cur_body.entries[cur_header.count - 1];

            header_cache_[block_index] = cur_header;
            writeBlockBody(block_index, cur_body);
            freeBlock(next_block_index);
        }
    }

public:
    explicit UnrolledMap(const std::string& filename = "unrolled_map")
        : header_filename_(filename + ".hdr"),
          body_filename_(filename + ".dat"),
          block_cache_(BLOCK_CACHE_CAPACITY)
    {
        initialise();
    }

    ~UnrolledMap() {
        saveMetaAndAllHeaders();
        header_file_.close();
        body_file_.close();
    }

    UnrolledMap(const UnrolledMap&) = delete;
    UnrolledMap& operator=(const UnrolledMap&) = delete;

    // === 插入 ===

    bool insert(const Key& key, const Value& value, const Tag& tag = Tag()) {
        Entry target{key, value, tag};

        // 空表：创建首个块
        if (meta_.head_block_index == NULL_BLOCK) {
            BlockHeader header;
            header.next_block_index = NULL_BLOCK;
            header.count = 1;
            header.max_entry = target;

            BlockBody body;
            body.entries[0] = target;

            meta_.head_block_index = allocateBlock(header, body);
            return true;
        }

        long long prev_block_index = NULL_BLOCK;
        long long cur_block_index = meta_.head_block_index;

        while (cur_block_index != NULL_BLOCK) {
            BlockHeader header = header_cache_[cur_block_index];

            // 目标可能位于当前块
            if (header.count > 0 && !(header.max_entry < target)) {
                BlockBody body;
                readBlockBody(cur_block_index, body);

                // 二分查找首个不小于 target 的位置
                long long lo = 0, hi = header.count - 1;
                while (lo < hi) {
                    long long mid = (lo + hi) / 2;
                    if (body.entries[mid] < target) lo = mid + 1;
                    else hi = mid;
                }

                // 完整键值对已存在，覆盖原键值对
                if (body.entries[lo] == target) {
                    body.entries[lo].value = value;
                } else {
                    // 右移并插入
                    for (long long i = header.count; i > lo; --i) {
                        body.entries[i] = body.entries[i - 1];
                    }
                    body.entries[lo] = target;
                    header.count++;
                }

                if (header.max_entry < target) {
                    header.max_entry = target;
                }

                header_cache_[cur_block_index] = header;
                writeBlockBody(cur_block_index, body);

                // 装满后裂块
                if (header.count == BLOCK_CAPACITY) {
                    splitBlock(cur_block_index);
                }
                return true;
            }

            prev_block_index = cur_block_index;
            cur_block_index = header.next_block_index;
        }

        // 目标大于所有块的最大元素，追加到末块
        BlockHeader header = header_cache_[prev_block_index];
        BlockBody body;
        readBlockBody(prev_block_index, body);
        body.entries[header.count++] = target;

        if (header.max_entry < target) {
            header.max_entry = target;
        }

        header_cache_[prev_block_index] = header;
        writeBlockBody(prev_block_index, body);

        if (header.count == BLOCK_CAPACITY) {
            splitBlock(prev_block_index);
        }
        return true;
    }

    // === 删除 ===

    bool erase(const Key& key, const Value& value, const Tag& tag = Tag()) {
        if (meta_.head_block_index == NULL_BLOCK) return false;

        Entry target{key, value, tag};
        long long prev_block_index = NULL_BLOCK;
        long long cur_block_index = meta_.head_block_index;

        while (cur_block_index != NULL_BLOCK) {
            BlockHeader header = header_cache_[cur_block_index];

            if (header.count > 0 && !(header.max_entry < target)) {
                BlockBody body;
                readBlockBody(cur_block_index, body);

                // 二分定位目标
                long long lo = 0, hi = header.count - 1;
                while (lo < hi) {
                    long long mid = (lo + hi) / 2;
                    if (body.entries[mid] < target) lo = mid + 1;
                    else hi = mid;
                }

                // 完整键值对不存在
                if (!(body.entries[lo] == target)) {
                    return false;
                }

                // 左移覆盖
                for (long long i = lo; i < header.count - 1; ++i) {
                    body.entries[i] = body.entries[i + 1];
                }
                header.count--;

                // 块已空：从占用链摘除并回收
                if (header.count == 0) {
                    long long next_block_index = header.next_block_index;

                    if (prev_block_index == NULL_BLOCK) {
                        meta_.head_block_index = next_block_index;
                    } else {
                        BlockHeader prev_header = header_cache_[prev_block_index];
                        prev_header.next_block_index = next_block_index;
                        header_cache_[prev_block_index] = prev_header;
                    }

                    freeBlock(cur_block_index);
                    return true;
                }

                header.max_entry = body.entries[header.count - 1];
                header_cache_[cur_block_index] = header;
                writeBlockBody(cur_block_index, body);

                // 尝试与后继块合并
                mergeBlock(cur_block_index);
                return true;
            }

            prev_block_index = cur_block_index;
            cur_block_index = header.next_block_index;
        }

        return false;
    }

    // === 查找 ===

    template<class Func>
    bool find(const Key& key, Func callback) const {
        if (meta_.head_block_index == NULL_BLOCK) return false;

        bool found = false;
        long long cur_block_index = meta_.head_block_index;

        while (cur_block_index != NULL_BLOCK) {
            BlockHeader header = header_cache_[cur_block_index];

            if (header.count == 0) {
                cur_block_index = header.next_block_index;
                continue;
            }

            // 本块最大键仍小于目标键，继续向后
            if (header.max_entry.key < key) {
                cur_block_index = header.next_block_index;
                continue;
            }

            BlockBody body;
            readBlockBody(cur_block_index, body);

            // 本块最小键已大于目标键，后续不可能命中
            if (key < body.entries[0].key) {
                return found;
            }

            // 二分查找首个不小于 key 的位置
            long long lo = 0, hi = header.count - 1;
            while (lo < hi) {
                long long mid = (lo + hi) / 2;
                if (body.entries[mid].key < key) lo = mid + 1;
                else hi = mid;
            }

            // 逐条处理该 key 对应的 value
            for (long long i = lo; i < header.count; ++i) {
                if (body.entries[i].key == key) {
                    callback(body.entries[i].value);
                    found = true;
                } else {
                    return found;
                }
            }

            cur_block_index = header.next_block_index;
        }

        return found;
    }

    // === 遍历 ===

    template<class Func>
    bool forEachValue(Func callback) const {
        if (meta_.head_block_index == NULL_BLOCK) {
            return false;
        }

        bool found = false;
        long long cur = meta_.head_block_index;

        while (cur != NULL_BLOCK) {
            const BlockHeader& header = header_cache_[cur];

            if (header.count > 0) {
                BlockBody body;
                readBlockBody(cur, body);

                for (long long i = 0; i < header.count; ++i) {
                    callback(body.entries[i].value);
                }

                found = true;
            }
            cur = header.next_block_index;
        }
        return found;
    }

    template<class Func>
    bool forEachEntry(Func callback) const {
        if (meta_.head_block_index == NULL_BLOCK) {
            return false;
        }

        bool found = false;
        long long cur = meta_.head_block_index;

        while (cur != NULL_BLOCK) {
            const BlockHeader& header = header_cache_[cur];

            if (header.count > 0) {
                BlockBody body;
                readBlockBody(cur, body);

                for (long long i = 0; i < header.count; ++i) {
                    callback(body.entries[i].key, body.entries[i].value);
                }

                found = true;
            }
            cur = header.next_block_index;
        }
        return found;
    }

    // === 清空 ===

    void clear() {
        header_file_.close();
        body_file_.close();

        std::fstream cleaner;
        cleaner.open(header_filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        cleaner.close();

        cleaner.open(body_filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        cleaner.close();

        block_cache_.clear();
        initialise();
    }
};