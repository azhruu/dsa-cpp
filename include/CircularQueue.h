#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

// Generic FIFO queue on a circular buffer (C++17).
template <typename T>
class CircularQueue {
    std::vector<T> buf_;
    std::size_t head_ = 0, size_ = 0;

public:
    // A capacity of 0 falls back to the default 8, like HashTable's
    // bucket count: an empty buffer made enqueue() grow to size 0
    // and then take an index modulo 0, crashing the process with a
    // division by zero on the very first element.
    explicit CircularQueue(std::size_t capacity = 8)
        : buf_(capacity ? capacity : 8) {}

    void enqueue(const T& value) {
        if (size_ == buf_.size()) grow();
        buf_[(head_ + size_) % buf_.size()] = value;
        ++size_;
    }

    T dequeue() {
        if (empty()) throw std::runtime_error("queue is empty");
        T v = buf_[head_];
        head_ = (head_ + 1) % buf_.size();
        --size_;
        return v;
    }

    const T& peek() const {
        if (empty()) throw std::runtime_error("queue is empty");
        return buf_[head_];
    }

    // Read-only membership query, matching contains() on the lists,
    // trees, hash table and heap: checking whether a value is still
    // queued used to mean dequeuing everything ahead of it. Scans
    // only the size_ live slots in queue order from the (possibly
    // wrapped) head, so a value already dequeued -- or left behind
    // in the buffer by clear() -- never matches. False when empty.
    bool contains(const T& value) const {
        for (std::size_t i = 0; i < size_; ++i) {
            if (buf_[(head_ + i) % buf_.size()] == value) return true;
        }
        return false;
    }

    // Snapshot of every element, front to back (dequeue order), as
    // a copy -- matching toVector() on both lists. peek() only reads
    // the front, so copying, printing or totalling the whole queue
    // used to mean dequeuing everything and enqueueing it back.
    // Reads only the size_ live slots from the (possibly wrapped)
    // head, so dequeued or cleared values left in the buffer never
    // appear; the snapshot is independent both ways and an empty
    // queue gives an empty vector.
    std::vector<T> toVector() const {
        std::vector<T> out;
        out.reserve(size_);
        for (std::size_t i = 0; i < size_; ++i) {
            out.push_back(buf_[(head_ + i) % buf_.size()]);
        }
        return out;
    }

    // How many occurrences of a value the queue holds, matching
    // count() on both lists: contains() only answers yes/no, so
    // checking for duplicates -- or knowing how many dequeue()
    // calls removing every copy takes -- meant scanning a
    // toVector() snapshot by hand. Scans only the size_ live slots
    // from the (possibly wrapped) head, so dequeued or cleared
    // values left in the buffer never count; 0 when absent/empty.
    std::size_t count(const T& value) const {
        std::size_t n = 0;
        for (std::size_t i = 0; i < size_; ++i) {
            if (buf_[(head_ + i) % buf_.size()] == value) ++n;
        }
        return n;
    }

    // Empty the queue so it can be reused: the head goes back to the
    // start of the buffer, so a wrapped queue reads in order again
    // after clearing. Capacity is kept, like the other structures'
    // clear() (HashTable, Graph, both lists).
    void clear() { head_ = 0; size_ = 0; }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

private:
    void grow() {
        std::vector<T> bigger(buf_.size() * 2);
        for (std::size_t i = 0; i < size_; ++i) bigger[i] = buf_[(head_ + i) % buf_.size()];
        buf_ = std::move(bigger);
        head_ = 0;
    }
};
