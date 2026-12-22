#pragma once
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

// Generic singly linked list implemented from scratch (C++17).
// Operations: push/pop front/back, front/back peek, insert/read/update/erase at index,
// erase value, find, reverse, toVector snapshot.
template <typename T>
class SinglyLinkedList {
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };
    Node* head_ = nullptr;
    std::size_t size_ = 0;

public:
    ~SinglyLinkedList() { clear(); }

    void pushFront(const T& value) {
        Node* n = new Node(value);
        n->next = head_;
        head_ = n;
        ++size_;
    }

    void pushBack(const T& value) {
        Node* n = new Node(value);
        if (!head_) { head_ = n; ++size_; return; }
        Node* cur = head_;
        while (cur->next) cur = cur->next;
        cur->next = n;
        ++size_;
    }

    // Read either end without removing anything — the only way to
    // inspect a list used to be toString(), which parses the whole
    // list into text. front() is O(1); back() walks to the tail
    // (a singly linked list keeps no tail pointer), so it is O(n).
    // Both throw on an empty list, like ArrayStack::peek().
    const T& front() const {
        if (empty()) throw std::runtime_error("list is empty");
        return head_->data;
    }

    const T& back() const {
        if (empty()) throw std::runtime_error("list is empty");
        Node* cur = head_;
        while (cur->next) cur = cur->next;
        return cur->data;
    }

    // Remove and return an end value, the counterparts of
    // pushFront/pushBack: until now the only way to take an element
    // out was erase(value), so using the list as a stack or queue
    // meant reading front()/back() and then erasing by value (which
    // removes the first match, not necessarily the end one when
    // duplicates exist). popFront() is O(1); popBack() walks to the
    // node before the tail, O(n), as there is no tail pointer.
    // Both throw on an empty list, like front()/back().
    T popFront() {
        if (empty()) throw std::runtime_error("list is empty");
        Node* tmp = head_;
        T value = tmp->data;
        head_ = tmp->next;
        delete tmp;
        --size_;
        return value;
    }

    T popBack() {
        if (empty()) throw std::runtime_error("list is empty");
        if (!head_->next) return popFront();   // single element
        Node* cur = head_;
        while (cur->next->next) cur = cur->next;
        T value = cur->next->data;
        delete cur->next;
        cur->next = nullptr;
        --size_;
        return value;
    }

    // Insert before the element currently at index (index == size
    // appends), matching DoublyLinkedList::insert — this list's
    // header has always promised insert-at-index, but the only ways
    // in were pushFront/pushBack, so placing a value in the middle
    // meant rebuilding the list. Walks to the node before the gap,
    // O(index); an index past the end throws, like the doubly
    // linked list, instead of silently appending.
    void insert(std::size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("index out of range");
        if (index == 0) { pushFront(value); return; }
        Node* cur = head_;
        for (std::size_t i = 0; i + 1 < index; ++i) cur = cur->next;
        Node* n = new Node(value);
        n->next = cur->next;
        cur->next = n;
        ++size_;
    }

    // Read the element at index (0-based) without removing it:
    // insert(index, value) could already place a value at a
    // position, but reading one back meant front()/back() for the
    // ends or parsing toString() for anything in the middle.
    // Walks from the head, O(index); an index at or past the end
    // throws std::out_of_range, like insert() past the end.
    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("index out of range");
        Node* cur = head_;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    // Remove and return the element at index (0-based), the
    // positional counterpart of insert(index, value) and at(index):
    // erase(value) takes the first matching value, so with
    // duplicates there was no way to remove a specific occurrence
    // by position. Walks to the node before the gap, O(index);
    // an index at or past the end throws std::out_of_range,
    // like at(), and leaves the list unchanged.
    T eraseAt(std::size_t index) {
        if (index >= size_) throw std::out_of_range("index out of range");
        if (index == 0) return popFront();
        Node* cur = head_;
        for (std::size_t i = 0; i + 1 < index; ++i) cur = cur->next;
        Node* tmp = cur->next;
        T value = tmp->data;
        cur->next = tmp->next;
        delete tmp;
        --size_;
        return value;
    }

    // Replace the element at index (0-based) in place, completing
    // the positional set insert/at/eraseAt started: updating a
    // value used to mean eraseAt(index) plus insert(index, value)
    // -- two walks and a needless allocation -- or rebuilding the
    // list. Walks from the head, O(index); size and links are
    // untouched, and an index at or past the end throws
    // std::out_of_range, like at(), and changes nothing.
    void set(std::size_t index, const T& value) {
        if (index >= size_) throw std::out_of_range("index out of range");
        Node* cur = head_;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        cur->data = value;
    }

    bool erase(const T& value) {
        if (!head_) return false;
        if (head_->data == value) {
            Node* tmp = head_; head_ = head_->next; delete tmp; --size_; return true;
        }
        Node* cur = head_;
        while (cur->next && !(cur->next->data == value)) cur = cur->next;
        if (!cur->next) return false;
        Node* tmp = cur->next; cur->next = tmp->next; delete tmp; --size_;
        return true;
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
        Node* prev = nullptr; Node* cur = head_;
        while (cur) { Node* nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
        head_ = prev;
    }

    void clear() {
        while (head_) { Node* tmp = head_; head_ = head_->next; delete tmp; }
        size_ = 0;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    std::string toString() const {
        std::string out = "[";
        for (Node* cur = head_; cur; cur = cur->next) {
            out += std::to_string(cur->data);
            if (cur->next) out += " -> ";
        }
        return out + "]";
    }
};
