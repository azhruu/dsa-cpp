# dsa-cpp

**Classic data structures, implemented from scratch in modern C++17** — header-only templates, RAII memory management, no STL containers doing the structures' own work. Companion to [dsa-java](https://github.com/azhruu/dsa-java), same syllabus in a second language.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![License](https://img.shields.io/badge/license-MIT-blue?style=for-the-badge)
![Status](https://img.shields.io/badge/status-actively%20building-brightgreen?style=for-the-badge)

## Implemented

| Area | Structures |
|---|---|
| Lists | Singly Linked List (push/pop at both ends, insert/read/update/erase at index, indexOf(value) first-occurrence position, count(value) occurrence tally, toVector() element snapshot, erase/find/reverse, destructor-cleaned) |
| Lists | Doubly Linked List (bidirectional, push/pop at both ends, insert/read/update/erase at index, indexOf(value) first-occurrence position, count(value) occurrence tally, toVector() element snapshot, forward/backward traversal) |
| Stacks | Array Stack (LIFO, exception on underflow, contains(value) membership check, count(value) occurrence tally, toVector() bottom-to-top element snapshot, clear() to empty and reuse) |
| Queues | Circular Queue (growable ring buffer, contains(value) membership check and count(value) occurrence tally over the live slots, toVector() front-to-back element snapshot over the live slots, clear() to empty and reuse) |
| Trees | Binary Search Tree (insert/search/erase, inorder/preorder/postorder/level-order traversals, min()/max() end reads, floor()/ceil() nearest-value queries) |
| Trees | AVL Tree (self-balancing via rotations, stays O(log n) on sorted input, level-order traversal, min()/max() end reads, floor()/ceil() nearest-value queries) |
| Heaps | Max/Min Heap (array-backed, push/pop in O(log n), remove(value) cancels an arbitrary element, contains(value) membership check, count(value) occurrence tally, O(n) heapify) + heap sort |
| Hash Tables | Hash Table (separate chaining, rehash at load factor 0.75, entries()/keys()/values() enumeration in bucket order) |
| Graphs | Graph (adjacency list, BFS/DFS, bfsDistances() hop-count query, directed + undirected edges, Dijkstra shortest path + path reconstruction, shortestPathLength() distance-only query, setEdgeWeight() re-prices an existing edge without removing it, hasPath() reachability query, topologicalSort() dependency order, isCyclic() cycle check, isUndirected() symmetry query, reverse() transpose with weights preserved, connectedComponents() weakly connected groups, isConnected() single-piece check, vertex/edge removal, removeUndirectedEdge() drops both directions of an undirected edge, in/out-degree queries, degree() total-degree query, inNeighbours() predecessors query, isolatedVertices() listing vertices with no edges in or out, sourceVertices()/sinkVertices() entry and exit points, edges() listing every directed edge, clear() to empty and reuse) |

## Build & run

```bash
./build.sh        # g++ -std=c++17, then runs the demo
```

Or with CMake (same compiler flags, out-of-source build):

```bash
cmake -S . -B build
cmake --build build
./build/demo          # printed demo of every structure
ctest --test-dir build   # the 650-check test suite
```

Requires any C++17 compiler (g++ / clang++) and CMake 3.16+ for the CMake path.

## Tests

```bash
./test.sh         # compiles test/test_main.cpp and runs it
```

`test/test_main.cpp` is an assertion-based test main for every structure — 659 checks covering list/stack/queue operations (including front()/back() end reads and at(index) positional reads on both linked lists (ends, middle, out-of-range and empty-list exceptions), eraseAt(index) positional removal on both linked lists (specific duplicate occurrence, head/last element, both link directions staying consistent, out-of-range and empty-list exceptions leaving the list unchanged), set(index, value) positional update on both linked lists (ends and middle, size and both link directions unchanged, out-of-range and empty-list exceptions leaving the list unchanged), indexOf(value) first-occurrence position on both linked lists (ends and middle, first of duplicates, absent and empty giving nullopt, composing with at()), count(value) occurrence tally on both linked lists (single, all-duplicates, absent and empty giving 0, one fewer after erase(value) removes a copy), toVector() element snapshot on both linked lists (list order, duplicates kept, empty giving an empty vector, snapshot independent of later list changes), popFront()/popBack() end removals on both linked lists (including popping the last element, empty-list exceptions and reuse after popping dry), clear() to empty and reuse on the stack and the queue including after the queue head has wrapped, contains() membership on both (bottom/top and front/back, duplicates, and dequeued or cleared queue values left in the buffer not matching), toVector() element snapshot on both (stack bottom-to-top and queue front-to-back order past a wrapped head, duplicates kept, empty and cleared giving an empty vector, snapshot independent of later changes), count(value) occurrence tally on both (duplicates, absent and empty giving 0, one fewer after pop/dequeue, dequeued or cleared queue copies in stale slots not counting), empty-pop exceptions, queue growth and a zero-capacity queue falling back to the default instead of crashing on its first enqueue), BST/AVL traversals (including level-order breadth-first order, a degenerate BST chain, and empty-tree level order), balance, min()/max() end reads (including after erases and empty-tree exceptions) and floor()/ceil() nearest-value queries (exact hit, gap, out-of-range and empty-tree cases), heap ordering, arbitrary-value remove() (middle, root, duplicate, missing and empty cases), contains() membership (root, leaf, missing, duplicate-after-remove and empty cases), count(value) occurrence tally (duplicates, absent and empty giving 0, one fewer after remove() and after pop()) and heap sort, hash-table collisions, rehashing and entries()/keys()/values() enumeration (including empty-table enumeration after clear()), and graph BFS/DFS, bfsDistances() hop counts, in/out-degree and degree() total-degree queries (including a self-loop counting 2), inNeighbours() predecessors, edge listing, reverse() transpose (including weight preservation), connectedComponents() weakly connected groups, isConnected() single-piece check (including the empty graph and an isolated vertex), isUndirected() symmetry query, undirected edge removal and vertex removal, setEdgeWeight() re-pricing (including rejection of a missing edge and of a negative weight, and pricing an unweighted edge) plus Dijkstra distances and path reconstruction. Any failure prints the section and line and exits non-zero. `src/main.cpp` remains the printed demo; the tests are the verification.

## Coming next

The roadmap is complete — every planned structure and the CMake build are done. Full plan: [ROADMAP.md](ROADMAP.md).

## License

MIT — see [LICENSE](LICENSE).
