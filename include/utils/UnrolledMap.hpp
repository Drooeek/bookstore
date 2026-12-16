#ifndef BPT_UNROLLEDMAP_HPP
#define BPT_UNROLLEDMAP_HPP

#include <fstream>
#include <string>
#include <vector>

constexpr long long BLOCK_SIZE = 4096;
constexpr long long BLOCK_CAP = 64;
constexpr long long NIL = -1;

template<class Key, class Value>
class UnrolledMap {
private:
    struct Entry {
        Key key;
        Value value;
    };
    struct Block {
        long long next_offset;
        long long prev_offset;
        long long count;
        Entry entries[BLOCK_CAP];

        bool is_full() const;
        bool find(const Key &key, Value &out) const;
        bool insert(const Key &key, const Value &value);
        bool erase(const Key &key);
    };
private:
    std::fstream file_;
    std::string file_name_;
    long long root_block_offset_;

    void update_root_offset();
    void get_root_offset();

    bool load_block(long long offset, Block &block);
    bool save_block(long long offset, const Block &block);
    long long append_block(const Block &block);

    void split(long long offset);
    void merge(long long offset);
public:
    UnrolledMap();
    ~UnrolledMap();

    bool find(const Key &key, const Value &value);
    bool insert(const Key &key, const Value &value);
    bool erase(const Key &key, const Value &value);

    template<typename Callback>
    void traverse(Callback callback);
};

#endif