# dsa-cpp — Build Roadmap

Each item lands as one complete, tested change.

- [x] Singly Linked List (template, RAII cleanup)
- [x] Array Stack
- [x] Circular Queue (growable)
- [x] Doubly Linked List
- [x] Binary Search Tree (insert/search/delete + traversals)
- [x] AVL Tree (rotations)
- [x] Max/Min Heap + heap sort
- [x] Hash Table (separate chaining)
- [x] Graph adjacency list + BFS/DFS
- [x] Dijkstra shortest path
- [x] Assertion-based test main for every structure
- [x] CMake build alongside build.sh
- [x] Graph removeVertex (removes a vertex with its incident edges and weights)
- [x] Graph inDegree/outDegree queries (polish)
- [x] Graph clear() to empty and reuse a graph (polish)
- [x] Graph edges() lists every directed edge as (from, to) pairs (polish)
- [x] Graph hasPath() reachability query (BFS, stops at the goal) (polish)
- [x] Graph topologicalSort() (Kahn's algorithm, empty vector on a cycle) (polish)
- [x] Graph isCyclic() cycle check (DFS, three-colour marking, incl. self-loops) (polish)
- [x] Graph reverse() transpose, every edge flipped with weights preserved and the original untouched (polish)
- [x] Graph connectedComponents() weakly connected groups, ignoring edge direction (polish)
- [x] Graph shortestPathLength() distance-only query (0 for start == goal, infinity when unreachable or a vertex is missing), so callers needing only the cost do not build the route (polish)
- [x] Graph inNeighbours() lists every predecessor of a vertex, complementing neighbours() (polish)
- [x] Graph isolatedVertices() lists vertices with no edges in or out, complementing connectedComponents() (polish)
- [x] Graph isUndirected() symmetry query — true when every edge has its reverse (self-loops count as their own reverse, empty graph is vacuously undirected) (polish)
- [x] Graph bfsDistances() hop-count query — distance in edges from a start vertex to every other vertex (-1 when unreachable), the unweighted counterpart of dijkstra() (polish)
- [x] Graph sourceVertices()/sinkVertices() entry and exit points — in-degree 0 / out-degree 0, complementing isolatedVertices() (polish)
- [x] Graph setEdgeWeight() re-prices an existing edge (weighted or unweighted) without removing it — addWeightedEdge refuses duplicates, so this is the only one-call way to change a cost; rejects a missing edge or a negative weight (polish)
- [x] Graph isConnected() weakly connected check — true when the whole graph is a single piece (direction ignored), the one-line form of connectedComponents().size() == 1; an empty graph and a lone vertex count as connected (polish)
- [x] Graph degree() total-degree query — in-degree + out-degree in one call, complementing inDegree()/outDegree(); a self-loop contributes 2, a missing vertex is 0 (polish)
- [x] SinglyLinkedList and DoublyLinkedList front()/back() — read either end without removing anything (front O(1) in both, back O(1) in the doubly linked list, O(n) walk in the singly linked list); the only way to inspect a list used to be parsing toString(), and both throw on an empty list like ArrayStack::peek() (polish)
- [x] ArrayStack and CircularQueue clear() to empty and reuse, matching the clear() HashTable, Graph and both lists already had (polish)
- [x] BinarySearchTree and AVLTree min()/max() — smallest/largest value by walking one spine (O(height), O(log n) in the AVL) instead of building a whole inorder traversal to read its ends; both throw on an empty tree like the lists' front()/back() (polish)
- [x] BinarySearchTree and AVLTree levelOrder() breadth-first traversal — root first, then each level left to right, showing the tree's shape that the depth-first traversals hide; empty tree gives an empty vector (polish)
- [x] Heap remove(value) — removes one occurrence of an arbitrary element, not just the top pop() takes, so a queued element can be cancelled before it reaches the front; the last element fills the gap and sifts up or down to restore the heap (O(n) scan to find it, O(log n) to repair; missing value and empty heap return false) (polish)
- [x] HashTable entries()/keys()/values() enumeration — every (key, value) pair, or just one side, in bucket order; the only way to see what a table held used to be parsing toString(), so copying, filtering or totalling a table was impossible (polish)
