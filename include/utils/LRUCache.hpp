#pragma once

#include <cstddef>
#include <list>
#include <unordered_map>
#include <functional>

template <class Key, class Value>
class LRUCache {
private:
    struct MapValue {
        Value value;
        typename std::list<Key>::iterator it;
    };
    
    using EvictCallback = std::function<void(const Key&, const Value&)>;
    
    long long max_size_;
    std::list<Key> order_;
    std::unordered_map<Key, MapValue> items_;
    EvictCallback on_evict_;

    void eraseOldest() {
        const Key& oldest = order_.back();
        auto it = items_.find(oldest);
        if (it != items_.end()) {
            if (on_evict_) on_evict_(oldest, it->second.value);
            items_.erase(it);
        }
        order_.pop_back();
    }

public:

    explicit LRUCache(long long max_size, EvictCallback on_evict = nullptr)
        : max_size_(max_size), on_evict_(std::move(on_evict)) {}

    bool get(const Key& key, Value& out) {
        auto it = items_.find(key);
        if (it == items_.end()) return false;
        order_.splice(order_.begin(), order_, it->second.it);
        out = it->second.value;
        return true;
    }

    void put(const Key& key, const Value& value) {
        auto it = items_.find(key);
        if (it != items_.end()) {
            it->second.value = value;
            order_.splice(order_.begin(), order_, it->second.it);
            return;
        }
        order_.push_front(key);
        items_.emplace(key, MapValue{value, order_.begin()});
        if (items_.size() > max_size_) {
            eraseOldest();
        }
    }

    bool erase(const Key& key) {
        auto it = items_.find(key);
        if (it == items_.end()) return false;
        order_.erase(it->second.it);
        items_.erase(it);
        return true;
    }

    void clear() { items_.clear(); order_.clear(); }

    std::size_t size() const { return items_.size(); }

    template <class Fn>
    void forEach(Fn&& fn) {
        for (auto& kv : items_) fn(kv.first, kv.second.value);
    }
};