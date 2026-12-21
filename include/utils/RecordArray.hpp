#pragma once

#include <fstream>
#include <string>

template<class T>
class RecordArray {
private:
    // === 常量定义 ===
    static constexpr long long NULL_BLOCK = -1;
    static constexpr long long BLOCK_SIZE = sizeof(T);

    // 空闲块首字段用于保存下一个空闲块编号
    static_assert(sizeof(T) >= sizeof(long long),
                  "RecordArray: T must be no smaller than long long to store a free-list pointer");
  

    // === 元数据结构 ===
    struct Meta {
        long long free_head_index;   // 空闲链表头块，NULL_BLOCK 表示无空闲块
        long long block_count;       // 总块数，包含空闲块与在用块
    };

private:
    // === 文件与运行状态 ===
    std::string filename_;
    mutable std::fstream file_;
    Meta meta_;

    // === 辅助：块偏移计算 ===

    long long blockOffset(long long block_index) const {
        return (long long)(sizeof(Meta)) + block_index * BLOCK_SIZE;
    }

    bool validIndex(long long block_index) const {
        return (block_index >= 0 && block_index <= meta_.block_count);
    }

    // === 初始化与持久化 ===

    // 打开或创建文件，并载入元数据
    void initialise() {
        // --- 打开文件，不存在则创建 ---
        file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        if (!file_.is_open()) {
            file_.clear();
            file_.open(filename_, std::ios::out | std::ios::binary);
            file_.close();
            file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        // --- 读取元数据，空文件则初始化 ---
        file_.seekg(0, std::ios::end);
        long long file_size = file_.tellg();

        if (file_size == 0) {
            meta_.free_head_index = NULL_BLOCK;
            meta_.block_count = 0;

            file_.clear();
            file_.seekp(0, std::ios::beg);
            file_.write(reinterpret_cast<const char*>(&meta_), sizeof(Meta));
        } else {
            file_.clear();
            file_.seekg(0, std::ios::beg);
            file_.read(reinterpret_cast<char*>(&meta_), sizeof(Meta));
        }
    }

    // 将内存中的元数据写回文件
    void saveMeta() {
        file_.clear();
        file_.seekp(0, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&meta_), sizeof(Meta));
    }

public:
    explicit RecordArray(const std::string& filename = "record_array")
        : filename_(filename)
    {
        initialise();
    }

    ~RecordArray() {
        saveMeta();
        file_.close();
    }

    RecordArray(const RecordArray&)            = delete;
    RecordArray& operator=(const RecordArray&) = delete;

    // === 写入块 ===

    long long append(const T& t) {
        long long block_index = NULL_BLOCK;

        if (meta_.free_head_index != NULL_BLOCK) {
            // 复用空闲链表头部块
            block_index = meta_.free_head_index;

            long long next_free = NULL_BLOCK;
            file_.clear();
            file_.seekg(blockOffset(block_index), std::ios::beg);
            file_.read(reinterpret_cast<char*>(&next_free), sizeof(long long));

            meta_.free_head_index = next_free;
        } else {
            // 无空闲块，追加到文件末尾
            block_index = meta_.block_count;
            meta_.block_count++;
        }

        file_.clear();
        file_.seekp(blockOffset(block_index), std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&t), sizeof(T));

        return block_index;
    }

    // === 更新指定块 ===

    bool update(long long block_index, const T& t) {
        if (!validIndex(block_index)) return false;

        file_.clear();
        file_.seekp(blockOffset(block_index), std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&t), sizeof(T));
        return true;
    }

    // === 读取指定块 ===

    bool get(long long block_index, T& t) const {
        if (!validIndex(block_index)) return false;

        file_.clear();
        file_.seekg(blockOffset(block_index), std::ios::beg);
        file_.read(reinterpret_cast<char*>(&t), sizeof(T));
        return true;
    }

    // === 回收块 ===

    bool erase(long long block_index) {
        if (!validIndex(block_index)) return false;

        file_.clear();
        file_.seekp(blockOffset(block_index), std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&meta_.free_head_index),
                    sizeof(long long));

        meta_.free_head_index = block_index;
        return true;
    }

    // === 清空 ===

    void clear() {
        file_.close();

        std::fstream cleaner;
        cleaner.open(filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        cleaner.close();

        initialise();
    }

    // == 块总数 ==

    long long size() const {
        return meta_.block_count;
    }
};
