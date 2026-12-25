// dsa-cpp — assertion-based tests for every structure.
//
// Unlike src/main.cpp (a printed demo), this file checks behaviour with
// assertions and fails loudly: any CHECK that fails is reported with the
// section and line, and the process exits non-zero. Run it with ./test.sh
// (g++ -std=c++17, no dependencies).
#include <algorithm>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include "../include/SinglyLinkedList.h"
#include "../include/DoublyLinkedList.h"
#include "../include/ArrayStack.h"
#include "../include/CircularQueue.h"
#include "../include/BinarySearchTree.h"
#include "../include/AVLTree.h"
#include "../include/Heap.h"
#include "../include/HashTable.h"
#include "../include/Graph.h"

namespace {

int g_checks = 0;
int g_failures = 0;
const char* g_section = "";

#define SECTION(name) do { g_section = name; } while (0)
#define CHECK(cond) do { \
    ++g_checks; \
    if (!(cond)) { \
        ++g_failures; \
        std::cout << "FAIL [" << g_section << "] line " << __LINE__ \
                  << ": " << #cond << "\n"; \
    } \
} while (0)

template <typename T>
bool vecEq(const std::vector<T>& a, const std::vector<T>& b) {
    return a == b;
}

// ---------------------------------------------------------------- lists

void testSinglyLinkedList() {
    SECTION("SinglyLinkedList");
    SinglyLinkedList<int> list;
    CHECK(list.empty());
    CHECK(list.size() == 0);

    list.pushBack(10); list.pushBack(20); list.pushBack(30);
    list.pushFront(5);
    CHECK(list.toString() == "[5 -> 10 -> 20 -> 30]");
    CHECK(list.size() == 4);
    CHECK(list.contains(20));
    CHECK(!list.contains(99));

    // front()/back() read either end without removing anything.
    CHECK(list.front() == 5);
    CHECK(list.back() == 30);
    CHECK(list.front() == 5);                  // peeking does not remove
    CHECK(list.size() == 4);

    bool threw = false;
    try { SinglyLinkedList<int> empty; empty.front(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { SinglyLinkedList<int> empty; empty.back(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    CHECK(list.erase(20));
    CHECK(list.toString() == "[5 -> 10 -> 30]");
    CHECK(!list.erase(99));                    // missing: no change
    CHECK(list.size() == 3);

    list.reverse();
    CHECK(list.toString() == "[30 -> 10 -> 5]");
    CHECK(list.front() == 30);                 // ends swap on reverse
    CHECK(list.back() == 5);

    CHECK(list.erase(30));                     // erase head
    CHECK(list.erase(5));                      // erase tail
    CHECK(list.toString() == "[10]");
    CHECK(list.erase(10));
    CHECK(list.empty());

    list.pushBack(1); list.pushBack(2);
    list.clear();
    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(!list.contains(1));

    // insert(index) places a value in the middle, matching
    // DoublyLinkedList::insert: index 0 is the head, index == size
    // appends, and past the end throws instead of appending.
    list.insert(0, 10);                        // into an empty list
    list.insert(1, 30);                        // append at size
    list.insert(1, 20);                        // middle
    CHECK(list.toString() == "[10 -> 20 -> 30]");
    CHECK(list.size() == 3);
    CHECK(list.front() == 10);
    CHECK(list.back() == 30);
    list.insert(0, 5);
    CHECK(list.toString() == "[5 -> 10 -> 20 -> 30]");
    bool threwInsert = false;
    try { list.insert(99, 1); } catch (const std::out_of_range&) { threwInsert = true; }
    CHECK(threwInsert);
    CHECK(list.size() == 4);                   // failed insert changed nothing

    // at(index) reads a position without removing it: the ends
    // match front()/back(), the middle is readable at last, and
    // an index at or past the end throws.
    CHECK(list.at(0) == 5);
    CHECK(list.at(1) == 10);
    CHECK(list.at(2) == 20);
    CHECK(list.at(3) == 30);
    CHECK(list.size() == 4);                   // reading removes nothing
    bool threwAt = false;
    try { list.at(4); } catch (const std::out_of_range&) { threwAt = true; }
    CHECK(threwAt);
    threwAt = false;
    try { SinglyLinkedList<int> empty; empty.at(0); } catch (const std::out_of_range&) { threwAt = true; }
    CHECK(threwAt);

    // eraseAt(index) removes by position, not by value: with
    // duplicates it takes the occurrence at the index, where
    // erase(value) would take the first match.
    SinglyLinkedList<int> dup;
    dup.pushBack(7); dup.pushBack(7); dup.pushBack(7);
    CHECK(dup.eraseAt(1) == 7);
    CHECK(dup.toString() == "[7 -> 7]");
    CHECK(dup.size() == 2);
    CHECK(dup.eraseAt(0) == 7);                // head by index
    CHECK(dup.eraseAt(0) == 7);                // last element
    CHECK(dup.empty());
    bool threwEraseAt = false;
    try { dup.eraseAt(0); } catch (const std::out_of_range&) { threwEraseAt = true; }
    CHECK(threwEraseAt);                       // empty list
    threwEraseAt = false;
    try { list.eraseAt(4); } catch (const std::out_of_range&) { threwEraseAt = true; }
    CHECK(threwEraseAt);                       // index == size
    CHECK(list.toString() == "[5 -> 10 -> 20 -> 30]");  // unchanged

    // set(index, value) replaces a position in place: ends and
    // middle update without changing size, and an index at or
    // past the end (or on an empty list) throws and changes
    // nothing. Restored afterwards for the pop checks below.
    list.set(0, 6);
    CHECK(list.front() == 6);
    list.set(3, 33);
    CHECK(list.back() == 33);
    list.set(1, 15);
    CHECK(list.toString() == "[6 -> 15 -> 20 -> 33]");
    CHECK(list.size() == 4);
    bool threwSet = false;
    try { list.set(4, 99); } catch (const std::out_of_range&) { threwSet = true; }
    CHECK(threwSet);                           // index == size
    CHECK(list.toString() == "[6 -> 15 -> 20 -> 33]");  // unchanged
    threwSet = false;
    try { SinglyLinkedList<int> empty; empty.set(0, 1); } catch (const std::out_of_range&) { threwSet = true; }
    CHECK(threwSet);                           // empty list
    list.set(0, 5); list.set(1, 10); list.set(3, 30);
    CHECK(list.toString() == "[5 -> 10 -> 20 -> 30]");

    // indexOf(value) reports the first occurrence's position so a
    // found value can feed at()/set()/eraseAt(); absent and empty
    // give nullopt. List is [5 -> 10 -> 20 -> 30] here.
    CHECK(list.indexOf(5) == std::optional<std::size_t>(0));
    CHECK(list.indexOf(20) == std::optional<std::size_t>(2));
    CHECK(list.indexOf(30) == std::optional<std::size_t>(3));
    CHECK(list.indexOf(99) == std::nullopt);
    CHECK(SinglyLinkedList<int>().indexOf(5) == std::nullopt);
    SinglyLinkedList<int> dupIdx;
    dupIdx.pushBack(7); dupIdx.pushBack(7); dupIdx.pushBack(7);
    CHECK(dupIdx.indexOf(7) == std::optional<std::size_t>(0));  // first match
    CHECK(list.at(*list.indexOf(20)) == 20);  // composes with at()

    // count(value) tallies every occurrence: contains() stops at
    // the first match and erase(value) removes only one, so
    // duplicates were uncountable without a hand walk. Absent and
    // empty give 0. List is [5 -> 10 -> 20 -> 30], dupIdx [7,7,7].
    CHECK(list.count(10) == 1);
    CHECK(list.count(99) == 0);
    CHECK(SinglyLinkedList<int>().count(5) == 0);
    CHECK(dupIdx.count(7) == 3);               // all duplicates
    CHECK(dupIdx.count(8) == 0);
    CHECK(dupIdx.erase(7));                    // removes one copy
    CHECK(dupIdx.count(7) == 2);               // one fewer remains
    SinglyLinkedList<int> single;
    single.pushBack(42);
    CHECK(single.count(42) == 1);
    CHECK(list.size() == 4);                   // counting removes nothing

    // toVector() snapshots every element in list order: toString()
    // only gave text, so copying or totalling meant parsing it.
    // Empty gives an empty vector, duplicates are kept, and the
    // snapshot is a copy both ways.
    CHECK(list.toVector() == std::vector<int>({5, 10, 20, 30}));
    CHECK(SinglyLinkedList<int>().toVector().empty());
    CHECK(single.toVector() == std::vector<int>({42}));
    CHECK(dupIdx.toVector() == std::vector<int>({7, 7}));
    std::vector<int> snap = list.toVector();
    snap[0] = 999;
    CHECK(list.front() == 5);                  // editing the copy is safe
    list.pushBack(40);
    CHECK(snap.size() == 4);                   // later pushes do not leak in
    CHECK(list.popBack() == 40);               // restore [5 -> 10 -> 20 -> 30]

    // popFront()/popBack() remove and return the end values, so the
    // list works as a stack/queue without erase-by-value (which
    // would take the first duplicate, not the end one).
    CHECK(list.popFront() == 5);
    CHECK(list.toString() == "[10 -> 20 -> 30]");
    CHECK(list.popBack() == 30);
    CHECK(list.toString() == "[10 -> 20]");
    CHECK(list.size() == 2);
    CHECK(list.popBack() == 20);
    CHECK(list.popFront() == 10);              // last element either way
    CHECK(list.empty());
    bool threwPop = false;
    try { list.popFront(); } catch (const std::runtime_error&) { threwPop = true; }
    CHECK(threwPop);
    threwPop = false;
    try { list.popBack(); } catch (const std::runtime_error&) { threwPop = true; }
    CHECK(threwPop);
    list.pushBack(7);                          // reusable after popping dry
    CHECK(list.popBack() == 7);
    CHECK(list.empty());
}

void testDoublyLinkedList() {
    SECTION("DoublyLinkedList");
    DoublyLinkedList<int> list;
    list.pushBack(10); list.pushBack(30);
    list.pushFront(5);
    list.insert(2, 20);                        // [5 <-> 10 <-> 20 <-> 30]
    CHECK(list.toString() == "[5 <-> 10 <-> 20 <-> 30]");
    CHECK(list.toStringReverse() == "[30 <-> 20 <-> 10 <-> 5]");
    CHECK(list.size() == 4);

    // front()/back() read either end without removing anything.
    CHECK(list.front() == 5);
    CHECK(list.back() == 30);
    CHECK(list.front() == 5);                  // peeking does not remove
    CHECK(list.size() == 4);

    bool threwEmpty = false;
    try { DoublyLinkedList<int> empty; empty.front(); } catch (const std::runtime_error&) { threwEmpty = true; }
    CHECK(threwEmpty);
    threwEmpty = false;
    try { DoublyLinkedList<int> empty; empty.back(); } catch (const std::runtime_error&) { threwEmpty = true; }
    CHECK(threwEmpty);

    bool threw = false;
    try { list.insert(99, 1); } catch (const std::out_of_range&) { threw = true; }
    CHECK(threw);

    // at(index) reads a position without removing it, walking
    // from the nearer end: both halves and the ends read back,
    // and an index at or past the end throws.
    CHECK(list.at(0) == 5);
    CHECK(list.at(1) == 10);
    CHECK(list.at(2) == 20);
    CHECK(list.at(3) == 30);
    CHECK(list.size() == 4);                   // reading removes nothing
    bool threwAt = false;
    try { list.at(4); } catch (const std::out_of_range&) { threwAt = true; }
    CHECK(threwAt);
    threwAt = false;
    try { DoublyLinkedList<int> empty; empty.at(0); } catch (const std::out_of_range&) { threwAt = true; }
    CHECK(threwAt);

    list.insert(0, 1);
    CHECK(list.toString() == "[1 <-> 5 <-> 10 <-> 20 <-> 30]");
    list.insert(5, 40);
    CHECK(list.toString() == "[1 <-> 5 <-> 10 <-> 20 <-> 30 <-> 40]");

    CHECK(list.erase(20));
    CHECK(list.toString() == "[1 <-> 5 <-> 10 <-> 30 <-> 40]");
    CHECK(!list.erase(20));
    CHECK(list.contains(30));
    CHECK(!list.contains(20));

    list.reverse();
    CHECK(list.toString() == "[40 <-> 30 <-> 10 <-> 5 <-> 1]");
    CHECK(list.toStringReverse() == "[1 <-> 5 <-> 10 <-> 30 <-> 40]");
    CHECK(list.front() == 40);                 // ends swap on reverse
    CHECK(list.back() == 1);

    // eraseAt(index) removes by position, not by value: with
    // duplicates it takes the occurrence at the index, and both
    // link directions plus head_/tail_ stay consistent.
    DoublyLinkedList<int> dup;
    dup.pushBack(7); dup.pushBack(8); dup.pushBack(7);
    CHECK(dup.eraseAt(2) == 7);                // the second 7, by index
    CHECK(dup.toString() == "[7 <-> 8]");
    CHECK(dup.toStringReverse() == "[8 <-> 7]");
    CHECK(dup.back() == 8);
    CHECK(dup.eraseAt(0) == 7);                // head by index
    CHECK(dup.front() == 8);
    CHECK(dup.eraseAt(0) == 8);                // last element
    CHECK(dup.empty());
    bool threwEraseAt = false;
    try { dup.eraseAt(0); } catch (const std::out_of_range&) { threwEraseAt = true; }
    CHECK(threwEraseAt);                       // empty list
    threwEraseAt = false;
    try { list.eraseAt(5); } catch (const std::out_of_range&) { threwEraseAt = true; }
    CHECK(threwEraseAt);                       // index == size
    CHECK(list.toString() == "[40 <-> 30 <-> 10 <-> 5 <-> 1]");  // unchanged

    // set(index, value) replaces a position in place, walking
    // from the nearer end: ends and middle update, both link
    // directions stay consistent, size is unchanged, and an
    // index at or past the end (or on an empty list) throws and
    // changes nothing. Restored for the pop checks below.
    list.set(0, 41);
    CHECK(list.front() == 41);
    list.set(4, 2);
    CHECK(list.back() == 2);
    list.set(2, 99);
    CHECK(list.toString() == "[41 <-> 30 <-> 99 <-> 5 <-> 2]");
    CHECK(list.toStringReverse() == "[2 <-> 5 <-> 99 <-> 30 <-> 41]");
    CHECK(list.size() == 5);
    bool threwSet = false;
    try { list.set(5, 99); } catch (const std::out_of_range&) { threwSet = true; }
    CHECK(threwSet);                           // index == size
    CHECK(list.toString() == "[41 <-> 30 <-> 99 <-> 5 <-> 2]");  // unchanged
    threwSet = false;
    try { DoublyLinkedList<int> empty; empty.set(0, 1); } catch (const std::out_of_range&) { threwSet = true; }
    CHECK(threwSet);                           // empty list
    list.set(0, 40); list.set(2, 10); list.set(4, 1);
    CHECK(list.toString() == "[40 <-> 30 <-> 10 <-> 5 <-> 1]");

    // indexOf(value) reports the first occurrence's position so a
    // found value can feed at()/set()/eraseAt(); absent and empty
    // give nullopt. List is [40 <-> 30 <-> 10 <-> 5 <-> 1] here.
    CHECK(list.indexOf(40) == std::optional<std::size_t>(0));
    CHECK(list.indexOf(10) == std::optional<std::size_t>(2));
    CHECK(list.indexOf(1) == std::optional<std::size_t>(4));
    CHECK(list.indexOf(99) == std::nullopt);
    CHECK(DoublyLinkedList<int>().indexOf(40) == std::nullopt);
    DoublyLinkedList<int> dupIdx;
    dupIdx.pushBack(7); dupIdx.pushBack(7); dupIdx.pushBack(7);
    CHECK(dupIdx.indexOf(7) == std::optional<std::size_t>(0));  // first match
    CHECK(list.at(*list.indexOf(10)) == 10);  // composes with at()

    // count(value) tallies every occurrence: contains() stops at
    // the first match and erase(value) removes only one, so
    // duplicates were uncountable without a hand walk. Absent and
    // empty give 0. List is [40 <-> 30 <-> 10 <-> 5 <-> 1].
    CHECK(list.count(10) == 1);
    CHECK(list.count(99) == 0);
    CHECK(DoublyLinkedList<int>().count(40) == 0);
    CHECK(dupIdx.count(7) == 3);               // all duplicates
    CHECK(dupIdx.count(8) == 0);
    CHECK(dupIdx.erase(7));                    // removes one copy
    CHECK(dupIdx.count(7) == 2);               // one fewer remains
    DoublyLinkedList<int> single;
    single.pushBack(42);
    CHECK(single.count(42) == 1);
    CHECK(list.size() == 5);                   // counting removes nothing

    // toVector() snapshots every element in list order: toString()
    // only gave text, so copying or totalling meant parsing it.
    // Empty gives an empty vector, duplicates are kept, and the
    // snapshot is a copy both ways.
    CHECK(list.toVector() == std::vector<int>({40, 30, 10, 5, 1}));
    CHECK(DoublyLinkedList<int>().toVector().empty());
    CHECK(single.toVector() == std::vector<int>({42}));
    CHECK(dupIdx.toVector() == std::vector<int>({7, 7}));
    std::vector<int> snap = list.toVector();
    snap[0] = 999;
    CHECK(list.front() == 40);                 // editing the copy is safe
    list.pushBack(50);
    CHECK(snap.size() == 5);                   // later pushes do not leak in
    CHECK(list.popBack() == 50);               // restore the list
    CHECK(list.toStringReverse() == "[1 <-> 5 <-> 10 <-> 30 <-> 40]");

    // popFront()/popBack() remove and return the end values in
    // O(1), so the list works as a deque without erase-by-value;
    // both link directions must stay consistent afterwards.
    CHECK(list.popFront() == 40);
    CHECK(list.toString() == "[30 <-> 10 <-> 5 <-> 1]");
    CHECK(list.toStringReverse() == "[1 <-> 5 <-> 10 <-> 30]");
    CHECK(list.popBack() == 1);
    CHECK(list.front() == 30);
    CHECK(list.back() == 5);
    CHECK(list.size() == 3);
    CHECK(list.popBack() == 5);
    CHECK(list.popFront() == 30);
    CHECK(list.popBack() == 10);               // last element either way
    CHECK(list.empty());
    CHECK(list.toString() == "[]");
    bool threwPop = false;
    try { list.popFront(); } catch (const std::runtime_error&) { threwPop = true; }
    CHECK(threwPop);
    threwPop = false;
    try { list.popBack(); } catch (const std::runtime_error&) { threwPop = true; }
    CHECK(threwPop);
    list.pushFront(9);                         // reusable after popping dry
    CHECK(list.popBack() == 9);
    CHECK(list.empty());

    list.clear();
    CHECK(list.empty());
    CHECK(list.toString() == "[]");
}

// ---------------------------------------------------------------- stack/queue

void testArrayStack() {
    SECTION("ArrayStack");
    ArrayStack<int> stack;
    CHECK(stack.empty());
    stack.push(1); stack.push(2); stack.push(3);
    CHECK(stack.size() == 3);
    CHECK(stack.peek() == 3);
    CHECK(stack.pop() == 3);
    CHECK(stack.pop() == 2);
    CHECK(stack.peek() == 1);
    CHECK(stack.pop() == 1);
    CHECK(stack.empty());

    bool threw = false;
    try { stack.pop(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { stack.peek(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    // clear() empties the stack and it can be reused afterwards.
    stack.push(4); stack.push(5);
    stack.clear();
    CHECK(stack.empty());
    CHECK(stack.size() == 0);
    stack.push(9);
    CHECK(stack.peek() == 9);
    CHECK(stack.pop() == 9);
    CHECK(stack.empty());

    // contains(value): read-only membership, stack untouched.
    CHECK(!stack.contains(9));                  // empty: false, no throw
    stack.push(10); stack.push(20); stack.push(20);
    CHECK(stack.contains(10));                  // the bottom
    CHECK(stack.contains(20));                  // the top (duplicated)
    CHECK(!stack.contains(99));                 // never there
    CHECK(stack.size() == 3);                   // nothing was popped
    CHECK(stack.pop() == 20);
    CHECK(stack.contains(20));                  // the other copy survives
    CHECK(stack.pop() == 20);
    CHECK(!stack.contains(20));                 // both gone now
    stack.clear();
    CHECK(!stack.contains(10));                 // cleared: no match

    // toVector() snapshots every element bottom to top (push
    // order), duplicates kept; peek() alone only reads the top.
    CHECK(stack.toVector().empty());            // empty: empty vector
    stack.push(10); stack.push(20); stack.push(20);
    CHECK(stack.toVector() == std::vector<int>({10, 20, 20}));
    CHECK(stack.size() == 3);                   // nothing was popped
    CHECK(stack.peek() == 20);
    std::vector<int> snap = stack.toVector();
    snap[0] = 99;                               // snapshot is a copy...
    CHECK(stack.contains(10));                  // ...so the stack is intact
    CHECK(!stack.contains(99));
    CHECK(stack.pop() == 20);
    CHECK(snap == std::vector<int>({99, 20, 20}));  // and vice versa
    stack.clear();
    CHECK(stack.toVector().empty());            // cleared: empty again

    // count(value): occurrence tally; contains() only answers
    // yes/no, so duplicates could not be told apart.
    CHECK(stack.count(20) == 0);                // empty: 0, no throw
    stack.push(10); stack.push(20); stack.push(20);
    CHECK(stack.count(10) == 1);
    CHECK(stack.count(20) == 2);                // both copies
    CHECK(stack.count(99) == 0);                // never there
    CHECK(stack.size() == 3);                   // nothing was popped
    CHECK(stack.pop() == 20);
    CHECK(stack.count(20) == 1);                // one fewer per pop
    stack.clear();
    CHECK(stack.count(10) == 0);                // cleared: no match
}

void testCircularQueue() {
    SECTION("CircularQueue");
    CircularQueue<int> queue(4);
    CHECK(queue.empty());
    queue.enqueue(7); queue.enqueue(8); queue.enqueue(9);
    CHECK(queue.peek() == 7);
    CHECK(queue.dequeue() == 7);
    CHECK(queue.peek() == 8);
    CHECK(queue.size() == 2);

    // Grow past the initial capacity and wrap around: order must hold.
    CircularQueue<int> big(2);
    for (int i = 1; i <= 10; ++i) big.enqueue(i);
    CHECK(big.size() == 10);
    for (int i = 1; i <= 10; ++i) CHECK(big.dequeue() == i);
    CHECK(big.empty());

    bool threw = false;
    try { big.dequeue(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { big.peek(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    // clear() empties the queue and it can be reused afterwards,
    // including after the head has wrapped around the buffer.
    queue.clear();
    CHECK(queue.empty());
    CHECK(queue.size() == 0);
    queue.enqueue(42);
    CHECK(queue.peek() == 42);
    CHECK(queue.dequeue() == 42);
    CHECK(queue.empty());
    for (int i = 1; i <= 10; ++i) big.enqueue(i);
    for (int i = 1; i <= 5; ++i) CHECK(big.dequeue() == i);  // head wrapped
    big.clear();
    CHECK(big.empty());
    big.enqueue(99); big.enqueue(100);
    CHECK(big.dequeue() == 99);

    // Capacity 0 falls back to the default instead of crashing on
    // the first enqueue (index modulo an empty buffer).
    CircularQueue<int> zeroCap(0);
    CHECK(zeroCap.empty());
    for (int i = 1; i <= 12; ++i) zeroCap.enqueue(i);   // past the fallback 8
    CHECK(zeroCap.size() == 12);
    CHECK(zeroCap.peek() == 1);
    for (int i = 1; i <= 12; ++i) CHECK(zeroCap.dequeue() == i);
    CHECK(zeroCap.empty());
    CHECK(big.dequeue() == 100);
    CHECK(big.empty());

    // contains(value): read-only membership over the live slots
    // only, in queue order from a wrapped head -- a dequeued or
    // cleared value left behind in the buffer must not match.
    CHECK(!queue.contains(42));                 // empty: false, no throw
    CircularQueue<int> wrapped(4);
    wrapped.enqueue(1); wrapped.enqueue(2);
    wrapped.enqueue(3); wrapped.enqueue(4);
    CHECK(wrapped.dequeue() == 1);
    CHECK(wrapped.dequeue() == 2);
    wrapped.enqueue(5); wrapped.enqueue(6);     // head wrapped, live: 3 4 5 6
    CHECK(wrapped.contains(3));                 // the front
    CHECK(wrapped.contains(6));                 // the back, past the wrap
    CHECK(!wrapped.contains(1));                // dequeued: stale slot
    CHECK(!wrapped.contains(2));                // dequeued: stale slot
    CHECK(!wrapped.contains(99));               // never there
    CHECK(wrapped.size() == 4);                 // nothing was dequeued
    CHECK(wrapped.peek() == 3);
    wrapped.clear();
    CHECK(!wrapped.contains(5));                // cleared: no match
    wrapped.enqueue(5); wrapped.enqueue(5);
    CHECK(wrapped.dequeue() == 5);
    CHECK(wrapped.contains(5));                 // the other copy survives
    CHECK(wrapped.dequeue() == 5);
    CHECK(!wrapped.contains(5));                // both gone now

    // toVector() snapshots every element front to back (dequeue
    // order) over the live slots only, past a wrapped head;
    // peek() alone only reads the front.
    CHECK(wrapped.toVector().empty());          // empty: empty vector
    wrapped.enqueue(1); wrapped.enqueue(2);
    wrapped.enqueue(3); wrapped.enqueue(4);
    CHECK(wrapped.dequeue() == 1);
    CHECK(wrapped.dequeue() == 2);
    wrapped.enqueue(5); wrapped.enqueue(5);     // head wrapped, live: 3 4 5 5
    CHECK(wrapped.toVector() == std::vector<int>({3, 4, 5, 5}));
    CHECK(wrapped.size() == 4);                 // nothing was dequeued
    CHECK(wrapped.peek() == 3);
    std::vector<int> snap = wrapped.toVector();
    snap[0] = 99;                               // snapshot is a copy...
    CHECK(wrapped.peek() == 3);                 // ...so the queue is intact
    CHECK(!wrapped.contains(99));
    CHECK(wrapped.dequeue() == 3);
    CHECK(snap == std::vector<int>({99, 4, 5, 5}));  // and vice versa
    wrapped.clear();
    CHECK(wrapped.toVector().empty());          // cleared: no stale slots

    // count(value): occurrence tally over the live slots only,
    // past a wrapped head; dequeued/cleared copies never count.
    CHECK(wrapped.count(5) == 0);               // empty: 0, no throw
    wrapped.enqueue(5); wrapped.enqueue(5);
    wrapped.enqueue(6); wrapped.enqueue(5);
    CHECK(wrapped.dequeue() == 5);              // head moves, live: 5 6 5
    wrapped.enqueue(5);                         // wraps, live: 5 6 5 5
    CHECK(wrapped.count(5) == 3);
    CHECK(wrapped.count(6) == 1);
    CHECK(wrapped.count(99) == 0);              // never there
    CHECK(wrapped.size() == 4);                 // nothing was dequeued
    CHECK(wrapped.dequeue() == 5);
    CHECK(wrapped.count(5) == 2);               // one fewer per dequeue
    wrapped.clear();
    CHECK(wrapped.count(5) == 0);               // cleared: no stale slots
}

// ---------------------------------------------------------------- trees

void testBinarySearchTree() {
    SECTION("BinarySearchTree");
    BinarySearchTree<int> bst;
    for (int v : {50, 30, 70, 20, 40, 60, 80}) CHECK(bst.insert(v));
    CHECK(!bst.insert(30));                    // duplicate rejected
    CHECK(bst.size() == 7);
    CHECK(bst.contains(40));
    CHECK(!bst.contains(99));
    CHECK(bst.height() == 2);

    CHECK(vecEq(bst.inorder(), std::vector<int>{20, 30, 40, 50, 60, 70, 80}));
    CHECK(vecEq(bst.preorder(), std::vector<int>{50, 30, 20, 40, 70, 60, 80}));
    CHECK(vecEq(bst.postorder(), std::vector<int>{20, 40, 30, 60, 80, 70, 50}));
    // Level order is breadth-first: root, then each level left to right.
    CHECK(vecEq(bst.levelOrder(), std::vector<int>{50, 30, 70, 20, 40, 60, 80}));
    CHECK(bst.toString() == "[20, 30, 40, 50, 60, 70, 80]");

    // min()/max() read the ends without a full traversal.
    CHECK(bst.min() == 20);
    CHECK(bst.max() == 80);

    // floor()/ceil() find the nearest stored value to a probe:
    // exact hits return the probe, gaps round to the neighbour,
    // and probes outside the range have no neighbour on that side.
    CHECK(bst.floor(50).value() == 50);        // exact hit
    CHECK(bst.ceil(50).value() == 50);
    CHECK(bst.floor(55).value() == 50);        // gap rounds down
    CHECK(bst.ceil(55).value() == 60);         // gap rounds up
    CHECK(!bst.floor(10).has_value());         // below the minimum
    CHECK(bst.ceil(10).value() == 20);
    CHECK(bst.floor(90).value() == 80);
    CHECK(!bst.ceil(90).has_value());          // above the maximum

    CHECK(bst.erase(20));                      // leaf
    CHECK(bst.erase(30));                      // one child (40)
    CHECK(bst.erase(50));                      // two children (root)
    CHECK(!bst.erase(99));
    CHECK(vecEq(bst.inorder(), std::vector<int>{40, 60, 70, 80}));
    CHECK(bst.size() == 4);
    CHECK(bst.min() == 40);                    // ends move after erases
    CHECK(bst.max() == 80);

    bst.clear();
    CHECK(bst.empty());
    CHECK(bst.height() == -1);
    CHECK(bst.inorder().empty());
    CHECK(bst.levelOrder().empty());
    CHECK(!bst.floor(50).has_value());         // empty tree: no neighbour
    CHECK(!bst.ceil(50).has_value());
    bool threwMin = false, threwMax = false;
    try { bst.min(); } catch (const std::runtime_error&) { threwMin = true; }
    try { bst.max(); } catch (const std::runtime_error&) { threwMax = true; }
    CHECK(threwMin);
    CHECK(threwMax);

    BinarySearchTree<int> chain;               // sorted input: a chain
    for (int v : {10, 20, 30}) chain.insert(v);
    CHECK(vecEq(chain.levelOrder(), std::vector<int>{10, 20, 30}));
}

void testAVLTree() {
    SECTION("AVLTree");
    AVLTree<int> avl;
    for (int v : {1, 2, 3, 4, 5, 6, 7}) CHECK(avl.insert(v));
    CHECK(!avl.insert(3));                     // duplicate rejected
    CHECK(avl.size() == 7);
    // Sorted input would make a plain BST 6 deep; the AVL stays shallow.
    CHECK(avl.isBalanced());
    CHECK(avl.height() <= 2);
    CHECK(vecEq(avl.inorder(), std::vector<int>{1, 2, 3, 4, 5, 6, 7}));
    // Balanced shape, so level order reads root 4, then 2/6, then leaves.
    CHECK(vecEq(avl.levelOrder(), std::vector<int>{4, 2, 6, 1, 3, 5, 7}));
    CHECK(avl.contains(4));
    CHECK(!avl.contains(9));
    // min()/max() read the ends without a full traversal.
    CHECK(avl.min() == 1);
    CHECK(avl.max() == 7);
    // floor()/ceil() nearest-value queries, as on the plain BST.
    CHECK(avl.floor(4).value() == 4);          // exact hit
    CHECK(avl.ceil(4).value() == 4);
    CHECK(!avl.floor(0).has_value());          // below the minimum
    CHECK(avl.ceil(0).value() == 1);
    CHECK(avl.floor(99).value() == 7);
    CHECK(!avl.ceil(99).has_value());          // above the maximum

    avl.erase(4);                              // root, two children
    CHECK(avl.isBalanced());
    CHECK(vecEq(avl.inorder(), std::vector<int>{1, 2, 3, 5, 6, 7}));
    avl.erase(1);
    avl.erase(7);
    CHECK(avl.isBalanced());
    CHECK(avl.height() <= 2);
    CHECK(avl.size() == 4);
    CHECK(!avl.erase(99));
    CHECK(avl.min() == 2);                     // ends move after erases
    CHECK(avl.max() == 6);

    // A bigger sorted run still stays logarithmic.
    AVLTree<int> big;
    for (int v = 1; v <= 100; ++v) big.insert(v);
    CHECK(big.isBalanced());
    CHECK(big.height() <= 9);                  // log2(100) ~ 7, plus margin
    CHECK(big.size() == 100);
    CHECK(big.min() == 1);
    CHECK(big.max() == 100);

    AVLTree<int> emptyAvl;
    CHECK(emptyAvl.levelOrder().empty());
    bool threwMin = false, threwMax = false;
    try { emptyAvl.min(); } catch (const std::runtime_error&) { threwMin = true; }
    try { emptyAvl.max(); } catch (const std::runtime_error&) { threwMax = true; }
    CHECK(threwMin);
    CHECK(threwMax);
}

// ---------------------------------------------------------------- heaps

void testHeap() {
    SECTION("Heap");
    MaxHeap<int> maxHeap;
    for (int v : {15, 10, 20, 8, 25, 5}) maxHeap.push(v);
    CHECK(maxHeap.isHeap());
    CHECK(maxHeap.top() == 25);
    CHECK(maxHeap.size() == 6);
    std::vector<int> desc;
    while (!maxHeap.empty()) desc.push_back(maxHeap.pop());
    CHECK(vecEq(desc, std::vector<int>{25, 20, 15, 10, 8, 5}));

    MinHeap<int> minHeap(std::vector<int>{15, 10, 20, 8, 25, 5});
    CHECK(minHeap.isHeap());
    CHECK(minHeap.top() == 5);
    std::vector<int> asc;
    while (!minHeap.empty()) asc.push_back(minHeap.pop());
    CHECK(vecEq(asc, std::vector<int>{5, 8, 10, 15, 20, 25}));

    bool threw = false;
    try { minHeap.pop(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { minHeap.top(); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    // remove(value): one occurrence from anywhere, heap stays valid.
    MaxHeap<int> cancellable;
    for (int v : {15, 10, 20, 8, 25, 5}) cancellable.push(v);
    CHECK(cancellable.remove(10));              // middle of the heap
    CHECK(cancellable.isHeap());
    CHECK(cancellable.size() == 5);
    CHECK(!cancellable.remove(10));             // already gone
    CHECK(!cancellable.remove(99));             // never there
    CHECK(cancellable.remove(25));              // the root
    CHECK(cancellable.top() == 20);
    CHECK(cancellable.isHeap());
    MinHeap<int> dups(std::vector<int>{4, 2, 4, 1, 2});
    CHECK(dups.remove(4));                      // one occurrence only
    CHECK(dups.size() == 4);
    CHECK(dups.isHeap());
    std::vector<int> rest;
    while (!dups.empty()) rest.push_back(dups.pop());
    CHECK(vecEq(rest, std::vector<int>{1, 2, 2, 4}));  // other 4 survives
    MaxHeap<int> single;
    single.push(7);
    CHECK(single.remove(7));                    // the only element
    CHECK(single.empty());
    CHECK(!single.remove(7));                   // empty: false, no throw

    // contains(value): read-only membership, heap untouched.
    MaxHeap<int> searchable;
    for (int v : {15, 10, 20, 8, 25, 5}) searchable.push(v);
    CHECK(searchable.contains(25));             // the root
    CHECK(searchable.contains(5));              // a leaf
    CHECK(!searchable.contains(99));            // never there
    CHECK(searchable.size() == 6);              // nothing was removed
    MinHeap<int> dupSearch(std::vector<int>{4, 2, 4, 1, 2});
    CHECK(dupSearch.remove(4));                 // one of the two 4s
    CHECK(dupSearch.contains(4));               // the other survives
    CHECK(dupSearch.remove(4));
    CHECK(!dupSearch.contains(4));              // both gone now
    CHECK(!single.contains(7));                 // empty: false, no throw

    // count(value) tallies every occurrence: contains() stops at
    // the first match and remove() takes one copy out, so
    // duplicates were uncountable without scanning toVector() by
    // hand. Absent and empty give 0; counting removes nothing.
    MaxHeap<int> dupCount(std::vector<int>{4, 2, 4, 1, 2, 4});
    CHECK(dupCount.count(4) == 3);              // all duplicates
    CHECK(dupCount.count(2) == 2);
    CHECK(dupCount.count(99) == 0);             // never there
    CHECK(single.count(7) == 0);                // empty: 0, no throw
    CHECK(dupCount.remove(4));                  // cancel one copy
    CHECK(dupCount.count(4) == 2);              // one fewer remains
    CHECK(dupCount.pop() == 4);                 // the top is a 4
    CHECK(dupCount.count(4) == 1);
    CHECK(dupCount.isHeap());                   // counting changed nothing

    CHECK(vecEq(Heap<int>::heapSort({9, 3, 7, 1, 8, 2, 6, 4, 5}),
                std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9}));
    CHECK(Heap<int>::heapSort({}).empty());
    CHECK(vecEq(Heap<int>::heapSort({4, 2, 4, 1, 2}),
                std::vector<int>{1, 2, 2, 4, 4}));
    CHECK(vecEq(Heap<int>::heapSort({42}), std::vector<int>{42}));
}

// ---------------------------------------------------------------- hash table

void testHashTable() {
    SECTION("HashTable");
    HashTable<std::string, int> scores(4);     // tiny: forces collisions
    CHECK(scores.insert("alice", 10));
    CHECK(scores.insert("bob", 20));
    CHECK(scores.insert("carol", 30));
    CHECK(scores.insert("dave", 40));
    CHECK(scores.insert("erin", 50));
    CHECK(scores.size() == 5);
    CHECK(scores.bucketCount() == 8);          // rehashed at load factor 0.75

    int v = 0;
    CHECK(scores.get("bob", v) && v == 20);
    CHECK(!scores.get("mallory", v));
    CHECK(scores.contains("dave"));
    CHECK(scores.contains("carol"));
    CHECK(!scores.insert("alice", 99));        // duplicate: value updated
    CHECK(scores.get("alice", v) && v == 99);
    CHECK(scores.size() == 5);

    CHECK(scores.erase("carol"));
    CHECK(!scores.erase("mallory"));
    CHECK(!scores.contains("carol"));
    CHECK(scores.size() == 4);
    CHECK(scores.get("erin", v) && v == 50);   // survivors intact after erase

    // entries()/keys()/values() enumerate the table in bucket order,
    // so the checks sort copies before comparing sequences.
    auto entries = scores.entries();
    CHECK(entries.size() == 4);
    int total = 0;
    bool entriesMatch = true;
    for (const auto& entry : entries) {
        total += entry.second;
        int stored = 0;
        if (!scores.get(entry.first, stored) || stored != entry.second) entriesMatch = false;
    }
    CHECK(total == 209);                       // 99 + 20 + 40 + 50
    CHECK(entriesMatch);
    auto keys = scores.keys();
    std::sort(keys.begin(), keys.end());
    CHECK(vecEq(keys, std::vector<std::string>{"alice", "bob", "dave", "erin"}));
    auto values = scores.values();
    std::sort(values.begin(), values.end());
    CHECK(vecEq(values, std::vector<int>{20, 40, 50, 99}));

    HashTable<int, std::string> byId;
    CHECK(byId.insert(7, "seven"));
    CHECK(byId.insert(42, "forty-two"));
    std::string s;
    CHECK(byId.get(42, s) && s == "forty-two");
    byId.clear();
    CHECK(byId.empty());
    CHECK(byId.size() == 0);
    CHECK(byId.entries().empty());
    CHECK(byId.keys().empty());
    CHECK(byId.values().empty());
}

// ---------------------------------------------------------------- graph

void testGraph() {
    SECTION("Graph");
    Graph<int> graph;
    for (int v : {1, 2, 3, 4, 5, 6}) CHECK(graph.addVertex(v));
    CHECK(!graph.addVertex(1));                // duplicate vertex
    CHECK(graph.addEdge(1, 2)); CHECK(graph.addEdge(1, 3));
    CHECK(graph.addEdge(2, 4)); CHECK(graph.addEdge(3, 4));
    CHECK(graph.addEdge(3, 5)); CHECK(graph.addEdge(4, 6));
    CHECK(graph.addEdge(5, 6));
    CHECK(!graph.addEdge(1, 2));              // duplicate edge
    CHECK(graph.vertexCount() == 6);
    CHECK(graph.edgeCount() == 7);
    CHECK(graph.hasEdge(1, 3));
    CHECK(!graph.hasEdge(3, 1));              // directed
    CHECK(vecEq(graph.neighbours(1), std::vector<int>{2, 3}));
    CHECK(graph.outDegree(1) == 2);
    CHECK(graph.inDegree(4) == 2);           // edges 2->4 and 3->4
    CHECK(graph.inDegree(1) == 0);           // nothing points at the root
    CHECK(graph.outDegree(99) == 0);         // missing vertex
    CHECK(graph.inDegree(99) == 0);
    CHECK(graph.degree(1) == 2);             // out 2, in 0
    CHECK(graph.degree(3) == 3);             // in 1 (from 1), out 2 (to 4 and 5)
    CHECK(graph.degree(4) == 3);             // in 2 (from 2 and 3), out 1 (to 6)
    CHECK(graph.degree(99) == 0);            // missing vertex
    CHECK(vecEq(graph.inNeighbours(4), std::vector<int>{2, 3}));  // edges 2->4 and 3->4
    CHECK(graph.inNeighbours(1).empty());      // nothing points at the root
    CHECK(graph.inNeighbours(99).empty());     // missing vertex
    CHECK(vecEq(graph.edges(), std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}}));

    CHECK(vecEq(graph.bfs(1), std::vector<int>{1, 2, 3, 4, 5, 6}));
    CHECK(vecEq(graph.dfs(1), std::vector<int>{1, 2, 4, 6, 3, 5}));
    CHECK(graph.bfs(99).empty());              // missing start
    CHECK(graph.dfs(99).empty());

    // bfsDistances(): hop counts from 1 — 2 and 3 are one edge away,
    // 4 (via 2) and 5 (via 3) are two away, 6 is three away.
    const std::map<int, int> hops = graph.bfsDistances(1);
    CHECK(hops.at(1) == 0);
    CHECK(hops.at(2) == 1);
    CHECK(hops.at(3) == 1);
    CHECK(hops.at(4) == 2);
    CHECK(hops.at(5) == 2);
    CHECK(hops.at(6) == 3);
    CHECK(graph.bfsDistances(99).empty());     // missing start
    Graph<int> split;
    split.addEdge(1, 2); split.addVertex(3);   // 3 is unreachable from 1
    CHECK(split.bfsDistances(1).at(3) == -1);
    CHECK(split.bfsDistances(1).at(2) == 1);

    CHECK(graph.hasPath(1, 6));            // 1->2->4->6 and 1->3->5->6
    CHECK(graph.hasPath(1, 5));
    CHECK(!graph.hasPath(6, 1));           // directed: no way back
    CHECK(graph.hasPath(3, 3));            // a vertex reaches itself
    CHECK(!graph.hasPath(1, 99));          // missing goal
    CHECK(!graph.hasPath(99, 1));          // missing start

    // Topological order: every vertex comes after its predecessors.
    CHECK(vecEq(graph.topologicalSort(), std::vector<int>{1, 2, 3, 4, 5, 6}));
    Graph<int> cyclic;
    cyclic.addEdge(1, 2); cyclic.addEdge(2, 3); cyclic.addEdge(3, 1);
    CHECK(cyclic.topologicalSort().empty());  // a cycle has no valid order
    Graph<int> emptyGraph;
    CHECK(emptyGraph.topologicalSort().empty());

    // Cycle check: the DAG is acyclic, the 1->2->3->1 graph is not,
    // and neither is an empty graph. A self-loop is a cycle too.
    CHECK(!graph.isCyclic());
    CHECK(cyclic.isCyclic());
    CHECK(!emptyGraph.isCyclic());
    Graph<int> selfLoop;
    selfLoop.addEdge(1, 1);
    CHECK(selfLoop.isCyclic());
    CHECK(selfLoop.degree(1) == 2);          // a self-loop counts in both degrees

    // connectedComponents(): weakly connected groups — edge direction
    // is ignored, so a vertex that only points at a group still
    // belongs to it. Components are ordered by their smallest vertex;
    // an isolated vertex is a component of one, an empty graph has none.
    Graph<int> islands;
    islands.addEdge(1, 2); islands.addEdge(2, 3);
    islands.addEdge(4, 5); islands.addVertex(6);  // isolated
    islands.addEdge(8, 7);  // one-way edge: 8 still joins 7's group
    CHECK(vecEq(islands.connectedComponents(), std::vector<std::vector<int>>{
        {1, 2, 3}, {4, 5}, {6}, {7, 8}}));
    CHECK(graph.connectedComponents().size() == 1);  // main graph is one piece
    CHECK(emptyGraph.connectedComponents().empty());
    Graph<int> oneWay;
    oneWay.addEdge(1, 2); oneWay.addEdge(3, 1);  // 3 can reach 1, not vice versa
    CHECK(oneWay.connectedComponents().size() == 1);  // direction ignored

    // isConnected(): the one-line form of the same question — true
    // when the graph is a single weakly connected piece, edge
    // direction ignored. An empty graph and a lone vertex count as
    // connected; one isolated vertex beside others breaks it.
    CHECK(graph.isConnected());
    CHECK(oneWay.isConnected());           // one-way edges still join
    CHECK(!islands.isConnected());         // four separate pieces
    CHECK(emptyGraph.isConnected());       // vacuously: no pieces at all
    Graph<int> lone;
    lone.addVertex(1);
    CHECK(lone.isConnected());
    Graph<int> pair;
    pair.addEdge(1, 2); pair.addVertex(3);  // 3 is isolated
    CHECK(!pair.isConnected());

    // isolatedVertices(): no edges in or out. Only 6 qualifies here:
    // 7 and 8 are joined by an edge, and every other vertex has one.
    CHECK(vecEq(islands.isolatedVertices(), std::vector<int>{6}));
    CHECK(graph.isolatedVertices().empty());       // every vertex is joined
    CHECK(emptyGraph.isolatedVertices().empty());
    Graph<int> selfLoopOnly;
    selfLoopOnly.addVertex(1); selfLoopOnly.addVertex(2);
    selfLoopOnly.addEdge(1, 1);  // a self-loop is still an edge
    CHECK(vecEq(selfLoopOnly.isolatedVertices(), std::vector<int>{2}));
    Graph<int> targetOnly;
    targetOnly.addEdge(1, 2); targetOnly.addVertex(3);
    CHECK(vecEq(targetOnly.isolatedVertices(), std::vector<int>{3}));
    // 2 is only ever a target, so it is not isolated either.

    // sourceVertices()/sinkVertices(): entry and exit points. Sources
    // have in-degree 0, sinks out-degree 0; an isolated vertex is
    // both, and a self-loop makes a vertex neither.
    CHECK(vecEq(graph.sourceVertices(), std::vector<int>{1}));
    CHECK(vecEq(graph.sinkVertices(), std::vector<int>{6}));
    CHECK(vecEq(islands.sourceVertices(), std::vector<int>{1, 4, 6, 8}));
    CHECK(vecEq(islands.sinkVertices(), std::vector<int>{3, 5, 6, 7}));
    CHECK(emptyGraph.sourceVertices().empty());
    CHECK(emptyGraph.sinkVertices().empty());
    // Self-loop vertex 1 is neither a source nor a sink; vertex 2,
    // with no edges at all, is both.
    CHECK(vecEq(selfLoopOnly.sourceVertices(), std::vector<int>{2}));
    CHECK(vecEq(selfLoopOnly.sinkVertices(), std::vector<int>{2}));
    // 2 is only ever a target: a sink, not a source.
    CHECK(vecEq(targetOnly.sourceVertices(), std::vector<int>{1, 3}));
    CHECK(vecEq(targetOnly.sinkVertices(), std::vector<int>{2, 3}));

    // reverse() (transpose): every edge flips direction, vertices and
    // weights are kept, and the original graph is untouched.
    Graph<int> reversed = graph.reverse();
    CHECK(vecEq(reversed.edges(), std::vector<std::pair<int, int>>{
        {2, 1}, {3, 1}, {4, 2}, {4, 3}, {5, 3}, {6, 4}, {6, 5}}));
    CHECK(reversed.vertexCount() == 6);
    CHECK(reversed.edgeCount() == 7);
    CHECK(reversed.hasEdge(2, 1));
    CHECK(!reversed.hasEdge(1, 2));           // direction really flipped
    CHECK(vecEq(graph.edges(), std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}}));
    CHECK(emptyGraph.reverse().vertexCount() == 0);  // empty stays empty
    Graph<std::string> weightedRevSrc;
    weightedRevSrc.addWeightedEdge("A", "B", 4);
    weightedRevSrc.addWeightedEdge("B", "C", 1);
    weightedRevSrc.addEdge("C", "A");          // unweighted edge
    Graph<std::string> weightedRev = weightedRevSrc.reverse();
    CHECK(weightedRev.hasEdge("B", "A"));
    CHECK(weightedRev.edgeWeight("B", "A") == 4);    // weight kept
    CHECK(weightedRev.edgeWeight("C", "B") == 1);
    CHECK(weightedRev.edgeWeight("A", "C") == 1.0);  // unweighted stays 1
    CHECK(!weightedRev.hasEdge("A", "B"));
    CHECK(weightedRev.edgeCount() == 3);

    CHECK(graph.removeEdge(3, 5));
    CHECK(!graph.hasEdge(3, 5));
    CHECK(graph.edgeCount() == 6);
    CHECK(!graph.removeEdge(3, 5));
    CHECK(vecEq(graph.edges(), std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 6}, {5, 6}}));  // 3->5 gone
    CHECK(vecEq(graph.bfs(1), std::vector<int>{1, 2, 3, 4, 6}));

    CHECK(graph.removeVertex(5));          // takes its outgoing 5->6 with it
    CHECK(!graph.hasVertex(5));
    CHECK(!graph.hasEdge(5, 6));
    CHECK(graph.vertexCount() == 5);
    CHECK(graph.edgeCount() == 5);
    CHECK(vecEq(graph.bfs(1), std::vector<int>{1, 2, 3, 4, 6}));
    CHECK(graph.removeVertex(4));          // also drops incoming 2->4, 3->4
    CHECK(!graph.hasEdge(2, 4));
    CHECK(!graph.hasEdge(3, 4));
    CHECK(graph.vertexCount() == 4);
    CHECK(graph.edgeCount() == 2);
    CHECK(graph.inDegree(6) == 0);           // both routes into 6 are gone
    CHECK(!graph.removeVertex(99));        // missing vertex

    Graph<std::string> weighted;
    weighted.addWeightedEdge("A", "B", 4);
    weighted.addWeightedEdge("B", "C", 1);
    CHECK(weighted.removeVertex("B"));     // drops both edges and weights
    CHECK(weighted.edgeWeight("A", "B") ==
          std::numeric_limits<double>::infinity());
    CHECK(weighted.edgeWeight("B", "C") ==
          std::numeric_limits<double>::infinity());
    CHECK(weighted.edgeCount() == 0);

    Graph<std::string> roads;
    CHECK(roads.addUndirectedEdge("A", "B"));
    CHECK(roads.addUndirectedEdge("B", "C"));
    CHECK(roads.hasEdge("A", "B"));
    CHECK(roads.hasEdge("B", "A"));
    CHECK(vecEq(roads.dfs("A"), std::vector<std::string>{"A", "B", "C"}));
    CHECK(roads.edgeWeight("A", "B") == 1.0);  // unweighted edge
    CHECK(roads.edgeWeight("A", "C") ==
          std::numeric_limits<double>::infinity());
    CHECK(vecEq(roads.edges(), std::vector<std::pair<std::string, std::string>>{
        {"A", "B"}, {"B", "A"}, {"B", "C"}, {"C", "B"}}));  // both directions

    // removeUndirectedEdge drops both directions at once; removing
    // only one would leave a stray one-way edge behind.
    CHECK(roads.removeUndirectedEdge("B", "C"));
    CHECK(!roads.hasEdge("B", "C"));
    CHECK(!roads.hasEdge("C", "B"));
    CHECK(roads.edgeCount() == 2);
    CHECK(!roads.removeUndirectedEdge("B", "C"));  // already gone
    CHECK(!roads.removeUndirectedEdge("A", "Z"));   // never existed

    // isUndirected(): every edge has its reverse. The main graph is
    // directed (1->2 with no 2->1), roads was built with
    // addUndirectedEdge, a self-loop is its own reverse, and an empty
    // graph is vacuously undirected. Adding the missing reverse
    // direction turns a one-way edge into a symmetric pair.
    CHECK(!graph.isUndirected());
    CHECK(roads.isUndirected());
    CHECK(emptyGraph.isUndirected());
    CHECK(selfLoop.isUndirected());
    Graph<int> almost;
    almost.addUndirectedEdge(1, 2);
    almost.addEdge(2, 3);                    // one-way edge breaks it
    CHECK(!almost.isUndirected());
    almost.addEdge(3, 2);                    // reverse added: symmetric again
    CHECK(almost.isUndirected());

    // clear() empties the graph — vertices, edges and weights — and
    // the same instance can be built up again afterwards.
    graph.clear();
    CHECK(graph.vertexCount() == 0);
    CHECK(graph.edgeCount() == 0);
    CHECK(graph.edges().empty());
    CHECK(!graph.hasVertex(1));
    CHECK(graph.bfs(1).empty());
    CHECK(graph.addEdge(7, 8));              // reuse after clear
    CHECK(graph.vertexCount() == 2);
    CHECK(graph.edgeCount() == 1);
    CHECK(graph.hasEdge(7, 8));
    CHECK(vecEq(graph.edges(), std::vector<std::pair<int, int>>{{7, 8}}));

    Graph<std::string> weightedClear;
    weightedClear.addWeightedEdge("A", "B", 4);
    weightedClear.clear();
    CHECK(weightedClear.vertexCount() == 0);
    CHECK(weightedClear.edgeCount() == 0);
    CHECK(weightedClear.edgeWeight("A", "B") ==
          std::numeric_limits<double>::infinity());
}

void testDijkstra() {
    SECTION("Dijkstra");
    Graph<std::string> map;
    map.addWeightedEdge("A", "B", 4);
    map.addWeightedEdge("A", "C", 2);
    map.addWeightedEdge("B", "C", 1);
    map.addWeightedEdge("B", "D", 5);
    map.addWeightedEdge("C", "D", 8);
    map.addWeightedEdge("C", "E", 10);
    map.addWeightedEdge("D", "E", 2);
    map.addWeightedEdge("D", "Z", 6);
    map.addWeightedEdge("E", "Z", 3);
    map.addVertex("Q");                        // isolated
    CHECK(!map.addWeightedEdge("A", "Z", -1)); // negative weight rejected
    CHECK(!map.addWeightedEdge("A", "B", 9));  // duplicate edge rejected
    CHECK(map.edgeWeight("A", "B") == 4);      // weight unchanged

    // setEdgeWeight() re-prices an existing edge without removing it:
    // D->Z drops from 6 to 1, so the cheapest A -> Z becomes
    // A-B-D-Z = 10 instead of A-B-D-E-Z = 14.
    CHECK(map.setEdgeWeight("D", "Z", 1));
    CHECK(map.edgeWeight("D", "Z") == 1);
    CHECK(map.shortestPathLength("A", "Z") == 10);
    CHECK(vecEq(map.shortestPath("A", "Z"),
                std::vector<std::string>{"A", "B", "D", "Z"}));
    CHECK(map.edgeCount() == 9);               // re-pricing adds no edge
    CHECK(map.setEdgeWeight("D", "Z", 6));     // priced back: route is 14 again
    CHECK(map.shortestPathLength("A", "Z") == 14);
    // Rejected, weight unchanged either way: no such edge, and a
    // negative weight (Dijkstra needs non-negative weights).
    CHECK(!map.setEdgeWeight("A", "Q", 3));
    CHECK(!map.setEdgeWeight("A", "B", -2));
    CHECK(map.edgeWeight("A", "B") == 4);
    // An unweighted edge (weight 1 by default) can be priced too.
    Graph<std::string> roads;
    roads.addEdge("A", "B");
    CHECK(roads.edgeWeight("A", "B") == 1.0);
    CHECK(roads.setEdgeWeight("A", "B", 7));
    CHECK(roads.edgeWeight("A", "B") == 7);

    const std::map<std::string, double> dist = map.dijkstra("A");
    CHECK(dist.at("A") == 0);
    CHECK(dist.at("B") == 4);
    CHECK(dist.at("C") == 2);
    CHECK(dist.at("D") == 9);
    CHECK(dist.at("E") == 11);
    CHECK(dist.at("Z") == 14);
    CHECK(dist.at("Q") == std::numeric_limits<double>::infinity());

    // Cheapest A -> Z is A-B-D-E-Z = 14 (the B->C edge is one-way).
    CHECK(vecEq(map.shortestPath("A", "Z"),
                std::vector<std::string>{"A", "B", "D", "E", "Z"}));
    CHECK(vecEq(map.shortestPath("A", "A"), std::vector<std::string>{"A"}));
    CHECK(map.shortestPath("A", "Q").empty()); // unreachable
    CHECK(map.dijkstra("nope").empty());       // missing start
    CHECK(map.shortestPathLength("A", "Z") == 14);
    CHECK(map.shortestPathLength("A", "A") == 0);
    CHECK(map.shortestPathLength("A", "Q") ==
          std::numeric_limits<double>::infinity()); // unreachable
    CHECK(map.shortestPathLength("A", "nope") ==
          std::numeric_limits<double>::infinity()); // missing goal
    CHECK(map.shortestPathLength("nope", "Z") ==
          std::numeric_limits<double>::infinity()); // missing start

    map.removeEdge("D", "E");
    CHECK(map.dijkstra("A").at("Z") == 15);    // next best route costs 15
    CHECK(map.shortestPath("A", "Z").size() == 4);
    CHECK(map.shortestPathLength("A", "Z") == 15);
}

} // namespace

int main() {
    testSinglyLinkedList();
    testDoublyLinkedList();
    testArrayStack();
    testCircularQueue();
    testBinarySearchTree();
    testAVLTree();
    testHeap();
    testHashTable();
    testGraph();
    testDijkstra();

    std::cout << "test_main: " << g_checks << " checks, "
              << g_failures << " failures\n";
    if (g_failures == 0) std::cout << "All tests passed\n";
    return g_failures == 0 ? 0 : 1;
}
