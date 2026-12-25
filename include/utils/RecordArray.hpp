#pragma once
#include "LRUCache.hpp"

#include <fstream>
#include <string>

template<class T>
class RecordArray {
private:
    static constexpr long long NULL_BLOCK = -1;
    static constexpr long long BLOCK_SIZE = sizeof(T);
    static constexpr long long BLOCK_CACHE_CAPACITY = 2048;

    static_assert(sizeof(T) >= sizeof(long long),
                  "RecordArray: T must be no smaller than long long to store a free-list pointer");

    struct Meta {
        long long free_head_index;   // 空闲链表头
        long long block_count;       // 总块数（含空闲块）
    };

    struct Block {
        T entry;
        bool dirty;
    };

    std::string filename_;
    mutable std::fstream file_;
    Meta meta_;
    mutable LRUCache<long long, Block> cache_; // write-back

    long long blockOffset(long long block_index) const {
        return (long long)sizeof(Meta) + block_index * BLOCK_SIZE;
    }

    bool validIndex(long long block_index) const {
        return block_index >= 0 && block_index < meta_.block_count;
    }

    void writeBlock(long long block_index, const T& t) {
        file_.clear();
        file_.seekp(blockOffset(block_index), std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&t), sizeof(T));
    }

    void readBlock(long long block_index, T& t) const {
        file_.clear();
        file_.seekg(blockOffset(block_index), std::ios::beg);
        file_.read(reinterpret_cast<char*>(&t), sizeof(T));
    }

    void saveMeta() {
        file_.clear();
        file_.seekp(0, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&meta_), sizeof(Meta));
    }

    void initialise() {
        file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        if (!file_.is_open()) {
            file_.clear();
            file_.open(filename_, std::ios::out | std::ios::binary);
            file_.close();
            file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        file_.seekg(0, std::ios::end);
        long long file_size = (long long)file_.tellg();

        if (file_size == 0) {
            meta_.free_head_index = NULL_BLOCK;
            meta_.block_count = 0;
            saveMeta();
        } else {
            file_.clear();
            file_.seekg(0, std::ios::beg);
            file_.read(reinterpret_cast<char*>(&meta_), sizeof(Meta));
        }
    }

    void flushDirty() {
        cache_.forEach([&](long long idx, Block& b) {
            if (b.dirty) {
                writeBlock(idx, b.entry);
                b.dirty = false;
            }
        });
        saveMeta();
    }

public:
    explicit RecordArray(const std::string& filename = "record_array")
        : filename_(filename),
          cache_(BLOCK_CACHE_CAPACITY, [&](long long index, const Block& b) {
                     if (b.dirty) writeBlock(index, b.entry);
                 })
    {
        initialise();
    }

    ~RecordArray() {
        flushDirty();
        file_.close();
    }

    RecordArray(const RecordArray&)            = delete;
    RecordArray& operator=(const RecordArray&) = delete;

    bool get(long long block_index, T& t) const {
        if (!validIndex(block_index)) return false;

        Block b;
        if (cache_.get(block_index, b)) {
            t = b.entry;
            return true;
        }
        readBlock(block_index, t);
        cache_.put(block_index, Block{t, false});
        return true;
    }

    bool update(long long block_index, const T& t) {
        if (!validIndex(block_index)) return false;
        cache_.put(block_index, Block{t, true});
        return true;
    }

    long long append(const T& t) {
        long long block_index;

        if (meta_.free_head_index != NULL_BLOCK) {
            block_index = meta_.free_head_index;
            long long next_free = NULL_BLOCK;
            file_.clear();
            file_.seekg(blockOffset(block_index), std::ios::beg);
            file_.read(reinterpret_cast<char*>(&next_free), sizeof(long long));
            meta_.free_head_index = next_free;
        } else {
            block_index = meta_.block_count++;
        }

        cache_.put(block_index, Block{t, true});
        return block_index;
    }

    bool erase(long long block_index) {
        if (!validIndex(block_index)) return false;

        cache_.erase(block_index);

        file_.clear();
        file_.seekp(blockOffset(block_index), std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&meta_.free_head_index),
                    sizeof(long long));

        meta_.free_head_index = block_index;
        return true;
    }

    void flush() { flushDirty(); }

    void clear() {
        cache_.clear();
        file_.close();
        std::fstream cleaner;
        cleaner.open(filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        cleaner.close();
        initialise();
    }

    long long size() const { return meta_.block_count; }
};