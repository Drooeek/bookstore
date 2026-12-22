#pragma once

#include <cstddef>
#include <list>
#include <unordered_map>

template <class Key, class Value>
class LRUCache {
private:
    // 哈希表的值：缓存值 + 在 LRU 链表中的位置
    struct MapValue {
        Value value;
        typename std::list<Key>::iterator it;
    };

    void eraseOldest() {
        const Key& oldest = order_.back();
        items_.erase(oldest);
        order_.pop_back();
    }

    long long max_size_;
    std::list<Key> order_;
    std::unordered_map<Key, MapValue> items_;

public:
    explicit LRUCache(long long max_size) : max_size_(max_size) {}

    // 找到时移到队首，并返回值的副本
    bool get(const Key& key, Value& out) {
        auto it = items_.find(key);
        if (it == items_.end()) return false;

        order_.splice(order_.begin(), order_, it->second.it);
        out = it->second.value;
        return true;
    }

    // 插入或更新，并移到队首
    void put(const Key& key, const Value& value) {
        auto it = items_.find(key);

        if (it != items_.end()) {
            it->second.value = value;
            order_.splice(order_.begin(), order_, it->second.it);
            return;
        }

        order_.push_front(key);
        items_.emplace(key, MapValue{value, order_.begin()});

        if (items_.size() > static_cast<std::size_t>(max_size_)) {
            eraseOldest();
        }
    }

    bool erase(const Key& key) {
        auto it = items_.find(key);
        if (it == items_.end()) {
            return false;
        }

        order_.erase(it->second.it);
        items_.erase(it);
        return true;
    }

    void clear() {
        items_.clear();
        order_.clear();
    }

    std::size_t size() const {
        return items_.size();
    }
};
