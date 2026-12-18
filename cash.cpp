#ifndef UNROLLED_MAP_HPP
#define UNROLLED_MAP_HPP

#include <string>
#include <fstream>
#include <vector>

template<class Key, class Value>
class UnrolledMap {
private:
    static constexpr long long BLOCK_CAPACITY = 512;
    static constexpr long long NULL_BLOCK = -1;
    static constexpr long long MERGE_LIMIT = BLOCK_CAPACITY * 5 / 6;

    struct Entry {
        Key key;
        Value value;
    };

    struct Block {
        long long next_offset;
        long long count;
        Entry entries[BLOCK_CAPACITY];
    };

    struct Meta {
        long long head_offset;
        long long end_offset;
        long long free_head_offset;
    };

    // ---------------- 比较辅助 ----------------

    static bool keyLess(const Key& a, const Key& b) {
        return a < b;
    }

    static bool keyEqual(const Key& a, const Key& b) {
        return !(a < b) && !(b < a);
    }

    static bool valueLess(const Value& a, const Value& b) {
        return a < b;
    }

    static bool valueEqual(const Value& a, const Value& b) {
        return !(a < b) && !(b < a);
    }

    static bool entryLess(const Entry& a, const Entry& b) {
        if (keyLess(a.key, b.key)) return true;
        if (keyLess(b.key, a.key)) return false;
        return valueLess(a.value, b.value);
    }

    static bool entryEqual(const Entry& a, const Entry& b) {
        return keyEqual(a.key, b.key) && valueEqual(a.value, b.value);
    }

private:
    std::string filename_;
    mutable std::fstream file_;
    Meta meta_;

    // ---------------- 初始化与元数据 ----------------

    void initialise() {
        file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);

        if (!file_.is_open()) {                            // 文件不存在
            file_.clear();
            file_.open(filename_, std::ios::out | std::ios::binary);
            file_.close();
            file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        file_.seekg(0, std::ios::end);
        long long file_size = file_.tellg();

        if (file_size < sizeof(Meta)) {           // 空文件
            meta_.head_offset = NULL_BLOCK;
            meta_.end_offset = sizeof(Meta);
            meta_.free_head_offset = NULL_BLOCK;
            saveMeta();
        } else {                                  // 非空文件
            loadMeta();
        }
    }

    void loadMeta() {
        file_.clear();
        file_.seekg(0, std::ios::beg);
        file_.read(reinterpret_cast<char*>(&meta_), sizeof(Meta));
    }

    void saveMeta() {
        file_.clear();
        file_.seekp(0, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&meta_), sizeof(Meta));
    }

    // ---------------- 块读写 ----------------

    void readBlock(long long target_offset, Block& in) const {
        file_.clear();
        file_.seekg(target_offset, std::ios::beg);
        file_.read(reinterpret_cast<char*>(&in), sizeof(Block));
    }

    void writeBlock(long long target_offset, const Block& out) {
        file_.clear();
        file_.seekp(target_offset, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&out), sizeof(Block));
    }

    // ---------------- 块分配与回收 ----------------

    long long allocateBlock(const Block& target_block) {
        if (meta_.free_head_offset != NULL_BLOCK) {
            long long recycled_offset = meta_.free_head_offset;
            Block recycled;
            readBlock(recycled_offset, recycled);
            meta_.free_head_offset = recycled.next_offset;

            writeBlock(recycled_offset, target_block);
            return recycled_offset;
        }

        long long new_offset = meta_.end_offset;
        meta_.end_offset += sizeof(Block);

        writeBlock(new_offset, target_block);
        return new_offset;
    }

    void freeBlock(long long target_offset) {
        if (target_offset == NULL_BLOCK) return;

        Block target_block;
        readBlock(target_offset, target_block);
        target_block.next_offset = meta_.free_head_offset;
        target_block.count = 0;
        writeBlock(target_offset, target_block);

        meta_.free_head_offset = target_offset;
    }

    // ---------------- 裂块与合块 ----------------

    void splitBlock(long long target_offset) {
        Block cur_block;
        readBlock(target_offset, cur_block);
        if (cur_block.count < BLOCK_CAPACITY) return;

        Block new_block;
        long long mid = cur_block.count / 2;
        long long right_count = cur_block.count - mid;

        for (long long i = 0; i < right_count; ++i) {
            new_block.entries[i] = cur_block.entries[mid + i];
        }
        new_block.count = right_count;
        new_block.next_offset = cur_block.next_offset;

        cur_block.count = mid;
        cur_block.next_offset = allocateBlock(new_block);

        writeBlock(target_offset, cur_block);
    }

    void mergeBlock(long long target_offset) {
        if (target_offset == NULL_BLOCK) return;

        Block cur_block;
        readBlock(target_offset, cur_block);
        long long next_offset = cur_block.next_offset;
        if (next_offset == NULL_BLOCK) return;

        Block next_block;
        readBlock(next_offset, next_block);

        if (cur_block.count + next_block.count <= MERGE_LIMIT) {
            for (long long i = 0; i < next_block.count; ++i) {
                cur_block.entries[cur_block.count + i] = next_block.entries[i];
            }
            cur_block.count += next_block.count;
            cur_block.next_offset = next_block.next_offset;
            writeBlock(target_offset, cur_block);
            freeBlock(next_offset);
        }
    }

public:
    explicit UnrolledMap(const std::string& filename = "unrolled_map.db")
        : filename_(filename) {
        initialise();
        loadMeta();
    }

    ~UnrolledMap() {
        saveMeta();
        file_.close();
    }

    UnrolledMap(const UnrolledMap&) = delete;
    UnrolledMap& operator=(const UnrolledMap&) = delete;

    bool insert(const Key& key, const Value& value) {
        Entry target{key, value};

        if (meta_.head_offset == NULL_BLOCK) {
            Block block;
            block.entries[0] = target;
            block.count = 1;
            block.next_offset = NULL_BLOCK;

            meta_.head_offset = allocateBlock(block);
            return true;
        }

        long long prev_offset = NULL_BLOCK;
        long long cur_offset = meta_.head_offset;

        while (cur_offset != NULL_BLOCK) {
            Block block;
            readBlock(cur_offset, block);

            if (block.count > 0 && !entryLess(block.entries[block.count - 1], target)) {
                long long lo = 0, hi = block.count - 1;
                while (lo < hi) {
                    long long mid = (lo + hi) / 2;
                    if (entryLess(block.entries[mid], target)) lo = mid + 1;
                    else hi = mid;
                }

                if (entryEqual(block.entries[lo], target)) {
                    return false;
                }

                for (long long i = block.count; i > lo; --i) {
                    block.entries[i] = block.entries[i - 1];
                }
                block.entries[lo] = target;
                block.count++;
                writeBlock(cur_offset, block);

                if (block.count == BLOCK_CAPACITY) {
                    splitBlock(cur_offset);
                }
                return true;
            }

            prev_offset = cur_offset;
            cur_offset = block.next_offset;
        }

        Block last_block;
        readBlock(prev_offset, last_block);
        last_block.entries[last_block.count++] = target;
        writeBlock(prev_offset, last_block);

        if (last_block.count == BLOCK_CAPACITY) {
            splitBlock(prev_offset);
        }
        return true;
    }

    bool erase(const Key& key, const Value& value) {
        if (meta_.head_offset == NULL_BLOCK) return false;

        Entry target{key, value};
        long long prev_offset = NULL_BLOCK;
        long long cur_offset = meta_.head_offset;

        while (cur_offset != NULL_BLOCK) {
            Block block;
            readBlock(cur_offset, block);

            if (block.count > 0 && !entryLess(block.entries[block.count - 1], target)) {
                long long lo = 0, hi = block.count - 1;
                while (lo < hi) {
                    long long mid = (lo + hi) / 2;
                    if (entryLess(block.entries[mid], target)) lo = mid + 1;
                    else hi = mid;
                }

                if (entryEqual(block.entries[lo], target)) {
                    for (long long i = lo; i < block.count - 1; ++i) {
                        block.entries[i] = block.entries[i + 1];
                    }
                    block.count--;

                    if (block.count == 0) {
                        long long next_offset = block.next_offset;
                        if (prev_offset == NULL_BLOCK) {
                            meta_.head_offset = next_offset;
                        } else {
                            Block prev_block;
                            readBlock(prev_offset, prev_block);
                            prev_block.next_offset = next_offset;
                            writeBlock(prev_offset, prev_block);
                        }
                        freeBlock(cur_offset);
                        return true;
                    }

                    writeBlock(cur_offset, block);
                    mergeBlock(cur_offset);
                    return true;
                } else {
                    return false;
                }
            }

            prev_offset = cur_offset;
            cur_offset = block.next_offset;
        }
        return false;
    }

    bool find(const Key& key, std::vector<Value>& value) const {
        value.clear();
        if (meta_.head_offset == NULL_BLOCK) return false;

        bool found = false;
        long long cur_offset = meta_.head_offset;

        while (cur_offset != NULL_BLOCK) {
            Block block;
            readBlock(cur_offset, block);

            if (block.count == 0) {
                cur_offset = block.next_offset;
                continue;
            }

            if (keyLess(key, block.entries[0].key)) {
                return found;
            }

            if (!keyLess(block.entries[block.count - 1].key, key)) {
                long long lo = 0, hi = block.count - 1;
                while (lo < hi) {
                    long long mid = (lo + hi) / 2;
                    if (keyLess(block.entries[mid].key, key)) lo = mid + 1;
                    else hi = mid;
                }

                for (long long i = lo; i < block.count; ++i) {
                    if (keyEqual(block.entries[i].key, key)) {
                        value.push_back(block.entries[i].value);
                        found = true;
                    } else {
                        return found;
                    }
                }
            }

            cur_offset = block.next_offset;
        }
        return found;
    }

    void clear() {
        file_.close();
        file_.open(filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        file_.close();
        initialise();
    }
};


#endif // UNROLLED_MAP_HPP