#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

// Generic LIFO stack on a dynamically growing array (C++17).
template <typename T>
class ArrayStack {
    std::vector<T> data_;

public:
    void push(const T& value) { data_.push_back(value); }

    T pop() {
        if (empty()) throw std::runtime_error("stack is empty");
        T v = data_.back();
        data_.pop_back();
        return v;
    }

    const T& peek() const {
        if (empty()) throw std::runtime_error("stack is empty");
        return data_.back();
    }

    // Read-only membership query, matching contains() on the lists,
    // trees, hash table and heap: checking whether a value is still
    // on the stack used to mean popping everything above it (or
    // below it) and pushing it back. Linear scan, false when empty.
    bool contains(const T& value) const {
        for (const T& v : data_) if (v == value) return true;
        return false;
    }

    // Empty the stack so it can be reused; capacity is kept, like
    // the other structures' clear() (HashTable, Graph, both lists).
    void clear() { data_.clear(); }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }
};
