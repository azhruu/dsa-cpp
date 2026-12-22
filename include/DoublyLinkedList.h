#pragma once
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

// Generic doubly linked list implemented from scratch (C++17).
// Each node points both ways, so insert/erase next to a known node and
// reverse traversal are O(1) / O(n) without rescanning from the head.
// Operations: push/pop front/back, front/back peek, insert/read/update/erase at index,
// erase value, find, reverse, toVector snapshot, forward and backward traversal.
template <typename T>
class DoublyLinkedList {
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    // Node at index (0-based); walks from the nearer end.
    Node* nodeAt(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("index out of range");
        Node* cur;
        if (index < size_ / 2) {
            cur = head_;
            for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        } else {
            cur = tail_;
            for (std::size_t i = size_ - 1; i > index; --i) cur = cur->prev;
        }
        return cur;
    }

    void unlink(Node* n) {
        if (n->prev) n->prev->next = n->next; else head_ = n->next;
        if (n->next) n->next->prev = n->prev; else tail_ = n->prev;
        delete n;
        --size_;
    }

public:
    ~DoublyLinkedList() { clear(); }

    void pushFront(const T& value) {
        Node* n = new Node(value);
        n->next = head_;
        if (head_) head_->prev = n; else tail_ = n;
        head_ = n;
        ++size_;
    }

    void pushBack(const T& value) {
        Node* n = new Node(value);
        n->prev = tail_;
        if (tail_) tail_->next = n; else head_ = n;
        tail_ = n;
        ++size_;
    }

    // Read either end without removing anything — the only way to
    // inspect a list used to be toString(), which parses the whole
    // list into text. Both are O(1) here (head_ and tail_ are kept),
    // and both throw on an empty list, like ArrayStack::peek().
    const T& front() const {
        if (empty()) throw std::runtime_error("list is empty");
        return head_->data;
    }

    const T& back() const {
        if (empty()) throw std::runtime_error("list is empty");
        return tail_->data;
    }

    // Remove and return an end value, the counterparts of
    // pushFront/pushBack: until now the only way to take an element
    // out was erase(value), so using the list as a deque meant
    // reading front()/back() and then erasing by value (which
    // removes the first match, not necessarily the end one when
    // duplicates exist). Both are O(1) here via head_/tail_ and
    // unlink(), and both throw on an empty list, like front()/back().
    T popFront() {
        if (empty()) throw std::runtime_error("list is empty");
        T value = head_->data;
        unlink(head_);
        return value;
    }

    T popBack() {
        if (empty()) throw std::runtime_error("list is empty");
        T value = tail_->data;
        unlink(tail_);
        return value;
    }

    // Insert before the element currently at index (index == size appends).
    void insert(std::size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("index out of range");
        if (index == 0) { pushFront(value); return; }
        if (index == size_) { pushBack(value); return; }
        Node* at = nodeAt(index);
        Node* n = new Node(value);
        n->prev = at->prev;
        n->next = at;
        at->prev->next = n;
        at->prev = n;
        ++size_;
    }

    // Read the element at index (0-based) without removing it:
    // insert(index, value) could already place a value at a
    // position, but reading one back meant front()/back() for the
    // ends or parsing toString() for anything in the middle.
    // Reuses nodeAt(), so it walks from the nearer end; an index
    // at or past the end throws std::out_of_range from nodeAt().
    const T& at(std::size_t index) const {
        return nodeAt(index)->data;
    }

    // Remove and return the element at index (0-based), the
    // positional counterpart of insert(index, value) and at(index):
    // erase(value) takes the first matching value, so with
    // duplicates there was no way to remove a specific occurrence
    // by position. Reuses nodeAt() (walks from the nearer end)
    // and unlink(), so head_/tail_ and both link directions stay
    // consistent; an index at or past the end throws
    // std::out_of_range from nodeAt() and changes nothing.
    T eraseAt(std::size_t index) {
        Node* n = nodeAt(index);
        T value = n->data;
        unlink(n);
        return value;
    }

    // Replace the element at index (0-based) in place, completing
    // the positional set insert/at/eraseAt started: updating a
    // value used to mean eraseAt(index) plus insert(index, value)
    // -- two walks and a needless allocation -- or rebuilding the
    // list. Reuses nodeAt(), so it walks from the nearer end;
    // size and both link directions are untouched, and an index
    // at or past the end throws std::out_of_range from nodeAt()
    // and changes nothing.
    void set(std::size_t index, const T& value) {
        nodeAt(index)->data = value;
    }

    // Erase the first node holding value; returns false if absent.
    bool erase(const T& value) {
        for (Node* cur = head_; cur; cur = cur->next) {
            if (cur->data == value) { unlink(cur); return true; }
        }
        return false;
    }

    bool contains(const T& value) const {
        for (Node* cur = head_; cur; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    // Position of the first occurrence of value, as an optional
    // index (nullopt when absent, including on an empty list).
    // contains() only answers yes/no, so feeding a found value
    // into the positional at()/set()/eraseAt() meant walking the
    // list by hand; duplicates report the first match, matching
    // erase(value). O(n) scan from the head.
    std::optional<std::size_t> indexOf(const T& value) const {
        std::size_t i = 0;
        for (Node* cur = head_; cur; cur = cur->next, ++i)
            if (cur->data == value) return i;
        return std::nullopt;
    }

    // How many occurrences of value the list holds (0 when absent,
    // including on an empty list). contains() only answers yes/no
    // and indexOf()/erase(value) stop at the first match, so
    // checking for duplicates -- or knowing how many erase() calls
    // removing every copy takes -- meant walking the list by hand.
    // Full O(n) scan, unlike contains(), which exits early.
    std::size_t count(const T& value) const {
        std::size_t n = 0;
        for (Node* cur = head_; cur; cur = cur->next)
            if (cur->data == value) ++n;
        return n;
    }

    // Snapshot of every element in list order, head first (empty
    // list gives an empty vector). toString() was the only way to
    // see the whole list, and it returns text, so copying,
    // sorting or totalling the elements meant parsing that text
    // or walking at(i) in a loop -- O(n^2) on the singly linked
    // list. The vector is a copy: changing it, or the list after
    // taking it, does not affect the other. O(n), reserved up
    // front from size_.
    std::vector<T> toVector() const {
        std::vector<T> out;
        out.reserve(size_);
        for (Node* cur = head_; cur; cur = cur->next) out.push_back(cur->data);
        return out;
    }

    void reverse() {
        for (Node* cur = head_; cur; cur = cur->prev) {
            Node* tmp = cur->prev;
            cur->prev = cur->next;
            cur->next = tmp;
        }
        Node* tmp = head_;
        head_ = tail_;
        tail_ = tmp;
    }

    void clear() {
        while (head_) { Node* tmp = head_; head_ = head_->next; delete tmp; }
        tail_ = nullptr;
        size_ = 0;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    std::string toString() const {
        std::string out = "[";
        for (Node* cur = head_; cur; cur = cur->next) {
            out += std::to_string(cur->data);
            if (cur->next) out += " <-> ";
        }
        return out + "]";
    }

    // Same elements, walked tail -> head: proves the prev links work.
    std::string toStringReverse() const {
        std::string out = "[";
        for (Node* cur = tail_; cur; cur = cur->prev) {
            out += std::to_string(cur->data);
            if (cur->prev) out += " <-> ";
        }
        return out + "]";
    }
};
