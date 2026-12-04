#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// Directed graph stored as an adjacency list, implemented from scratch
// (C++17). Vertices are kept in a std::map so iteration (and therefore
// traversal order) is deterministic. Edges are directed by default;
// addUndirectedEdge adds both directions. BFS returns vertices in
// breadth-first visit order, DFS in depth-first (preorder) visit order;
// both return an empty vector when the start vertex is not in the graph.
// bfsDistances() gives the hop count from a start vertex to every other
// vertex (-1 when unreachable), the unweighted counterpart of dijkstra().
// Vertices are created on demand by addEdge, so addVertex is only
// needed for isolated vertices. topologicalSort() (Kahn's algorithm)
// returns a valid dependency order, or an empty vector when the graph
// has a cycle; isCyclic() answers the same question directly (DFS,
// three-colour marking), including self-loops. isUndirected() reports
// whether every edge has its reverse, so the graph behaves as
// undirected even though its edges were added one direction at a time. reverse() returns the
// transpose: every edge flipped, weights preserved, original untouched.
// connectedComponents() groups vertices joined by an edge in either
// direction (weakly connected components), ignoring edge direction.
// isolatedVertices() lists the vertices with no edges in or out.
// isConnected() is the one-line form of that question: true when the
// whole graph is a single weakly connected piece (an empty graph and
// a lone vertex count as connected, an isolated vertex beside others
// does not).
// sourceVertices()/sinkVertices() list the entry and exit points
// (in-degree 0 / out-degree 0); an isolated vertex is both at once.
// degree() is the total of the two, so a vertex's overall
// connectedness is one call (a self-loop contributes 2).
//
// Weighted edges (addWeightedEdge) carry a non-negative double weight
// for Dijkstra's algorithm. Edges added with plain addEdge count as
// weight 1 in Dijkstra, so dijkstra() works on any graph; edgeWeight()
// returns the stored weight, 1 for an unweighted edge, and infinity
// when there is no edge at all. setEdgeWeight() re-prices an existing
// edge (weighted or unweighted) without removing it — addWeightedEdge
// refuses duplicates, so this is the only one-call way to change a
// cost. Dijkstra returns infinity for vertices
// unreachable from the start, and shortestPath() returns an empty
// vector when no path exists; shortestPathLength() gives just the
// cheapest distance (infinity when unreachable) without building
// the route.
template <typename T>
class Graph {
    std::map<T, std::vector<T>> adjacency_;
    std::map<std::pair<T, T>, double> weights_;
    std::size_t edgeCount_ = 0;

public:
    bool addVertex(const T& v) {
        if (adjacency_.count(v)) return false;
        adjacency_[v] = {};
        return true;
    }

    bool hasVertex(const T& v) const { return adjacency_.count(v) != 0; }

    // Adds a directed edge from -> to, creating missing vertices.
    // Returns false (and adds nothing) when the edge already exists.
    bool addEdge(const T& from, const T& to) {
        if (!hasVertex(from)) addVertex(from);
        if (!hasVertex(to)) addVertex(to);
        for (const T& n : adjacency_[from]) {
            if (n == to) return false;
        }
        adjacency_[from].push_back(to);
        ++edgeCount_;
        return true;
    }

    // Adds both directions; true when at least one of them was new.
    bool addUndirectedEdge(const T& a, const T& b) {
        bool first = addEdge(a, b);
        bool second = addEdge(b, a);
        return first || second;
    }

    // Adds a directed edge with a weight for Dijkstra. Negative
    // weights are rejected (Dijkstra needs non-negative weights) and
    // an edge that already exists keeps its old weight; both cases
    // return false and add nothing.
    bool addWeightedEdge(const T& from, const T& to, double weight) {
        if (weight < 0) return false;
        if (!addEdge(from, to)) return false;
        weights_[{from, to}] = weight;
        return true;
    }

    // Weighted version of addUndirectedEdge; true when at least one
    // direction was new.
    bool addWeightedUndirectedEdge(const T& a, const T& b, double weight) {
        bool first = addWeightedEdge(a, b, weight);
        bool second = addWeightedEdge(b, a, weight);
        return first || second;
    }

    // Re-prices an existing edge without removing it: addWeightedEdge
    // refuses a duplicate edge, so without this the only way to
    // change a weight was removeEdge + addWeightedEdge — two calls
    // that briefly leave the edge gone. Returns false (and changes
    // nothing) when the edge does not exist or the weight is
    // negative (Dijkstra needs non-negative weights). Works on an
    // unweighted edge too: it counts as weight 1 until it is priced.
    bool setEdgeWeight(const T& from, const T& to, double weight) {
        if (weight < 0) return false;
        if (!hasEdge(from, to)) return false;
        weights_[{from, to}] = weight;
        return true;
    }

    // Weight of an edge: the stored weight, 1 for an unweighted edge,
    // infinity when there is no edge.
    double edgeWeight(const T& from, const T& to) const {
        auto it = weights_.find({from, to});
        if (it != weights_.end()) return it->second;
        return hasEdge(from, to) ? 1.0 : std::numeric_limits<double>::infinity();
    }

    bool hasEdge(const T& from, const T& to) const {
        auto it = adjacency_.find(from);
        if (it == adjacency_.end()) return false;
        for (const T& n : it->second) {
            if (n == to) return true;
        }
        return false;
    }

    bool removeEdge(const T& from, const T& to) {
        auto it = adjacency_.find(from);
        if (it == adjacency_.end()) return false;
        std::vector<T>& ns = it->second;
        for (std::size_t i = 0; i < ns.size(); ++i) {
            if (ns[i] == to) {
                ns.erase(ns.begin() + static_cast<std::ptrdiff_t>(i));
                weights_.erase({from, to});
                --edgeCount_;
                return true;
            }
        }
        return false;
    }

    // Removes both directions of an undirected edge; true when at
    // least one of them existed. Removing only one direction would
    // leave a stray one-way edge, so callers of addUndirectedEdge
    // should remove with this instead of removeEdge. Works for
    // weighted undirected edges too: removeEdge drops the stored
    // weight of each direction it removes.
    bool removeUndirectedEdge(const T& a, const T& b) {
        bool first = removeEdge(a, b);
        bool second = removeEdge(b, a);
        return first || second;
    }

    // Removes a vertex and every edge touching it, outgoing and
    // incoming, including any stored weights for those edges.
    // Returns false when the vertex is not in the graph.
    bool removeVertex(const T& v) {
        auto it = adjacency_.find(v);
        if (it == adjacency_.end()) return false;
        edgeCount_ -= it->second.size();  // v's outgoing edges
        adjacency_.erase(it);
        for (auto& pair : adjacency_) {
            std::vector<T>& ns = pair.second;
            for (std::size_t i = 0; i < ns.size(); ++i) {
                if (ns[i] == v) {
                    ns.erase(ns.begin() + static_cast<std::ptrdiff_t>(i));
                    weights_.erase({pair.first, v});
                    --edgeCount_;  // an incoming edge to v
                    break;  // at most one edge per (from, to) pair
                }
            }
        }
        // Drop weights of v's own outgoing edges (a self-loop's weight
        // is covered here too, since v is already gone from adjacency_).
        for (auto wit = weights_.begin(); wit != weights_.end();) {
            if (wit->first.first == v) wit = weights_.erase(wit);
            else ++wit;
        }
        return true;
    }

    // Removes every vertex, edge and stored weight, leaving an empty
    // graph that can be built up again with the same instance.
    void clear() {
        adjacency_.clear();
        weights_.clear();
        edgeCount_ = 0;
    }

    std::vector<T> neighbours(const T& v) const {
        auto it = adjacency_.find(v);
        return it == adjacency_.end() ? std::vector<T>{} : it->second;
    }

    // Predecessors: every vertex with an edge into v — the complement
    // of neighbours(), which lists v's successors. Listed in sorted
    // vertex order (vertices are stored in a map), and empty when v is
    // missing. A self-loop makes v its own predecessor.
    std::vector<T> inNeighbours(const T& v) const {
        std::vector<T> out;
        if (!hasVertex(v)) return out;
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) {
                if (n == v) { out.push_back(pair.first); break; }
            }
        }
        return out;
    }

    // Isolated vertices: vertices with no edges in or out (in-degree
    // and out-degree both 0), so they take part in nothing — the
    // complement of the vertices that appear in edges(). Listed in
    // sorted vertex order (vertices are stored in a map); an empty
    // graph has none. A self-loop makes a vertex non-isolated, and a
    // vertex that is only ever a target is not isolated either.
    std::vector<T> isolatedVertices() const {
        std::vector<T> out;
        for (const auto& pair : adjacency_) {
            if (!pair.second.empty()) continue;  // has outgoing edges
            if (inDegree(pair.first) == 0) out.push_back(pair.first);
        }
        return out;
    }

    // Source vertices: vertices with no edges arriving (in-degree 0),
    // the entry points of the graph — where a traversal or a
    // topological sort starts. Sink vertices are the mirror image:
    // vertices with no edges leaving (out-degree 0), where paths end.
    // Both complement isolatedVertices(), which is the intersection
    // of the two. Listed in sorted vertex order (vertices are stored
    // in a map); an empty graph has neither. A self-loop makes a
    // vertex neither a source nor a sink, and an isolated vertex is
    // both at once.
    std::vector<T> sourceVertices() const {
        std::vector<T> out;
        for (const auto& pair : adjacency_) {
            if (inDegree(pair.first) == 0) out.push_back(pair.first);
        }
        return out;
    }

    std::vector<T> sinkVertices() const {
        std::vector<T> out;
        for (const auto& pair : adjacency_) {
            if (pair.second.empty()) out.push_back(pair.first);
        }
        return out;
    }

    // Out-degree: number of edges leaving v (0 when v is missing).
    std::size_t outDegree(const T& v) const {
        auto it = adjacency_.find(v);
        return it == adjacency_.end() ? 0 : it->second.size();
    }

    // In-degree: number of edges arriving at v (0 when v is missing).
    // A self-loop counts once in each degree.
    std::size_t inDegree(const T& v) const {
        if (!hasVertex(v)) return 0;
        std::size_t count = 0;
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) {
                if (n == v) ++count;
            }
        }
        return count;
    }

    // Total degree: edges touching v in either direction — the sum
    // of inDegree() and outDegree(), the one-call form of the pair
    // for callers who only need how connected a vertex is. A
    // self-loop counts once in each degree, so it contributes 2;
    // a missing vertex has degree 0.
    std::size_t degree(const T& v) const {
        return inDegree(v) + outDegree(v);
    }

    // Transpose: a new graph with every vertex kept and every edge
    // flipped (to -> from). Weighted edges keep their weight in the
    // reversed direction; unweighted edges stay unweighted. The
    // original graph is untouched, so reverse() twice returns a graph
    // equal to the original (same edges, insertion order aside).
    Graph<T> reverse() const {
        Graph<T> out;
        for (const T& v : vertices()) out.addVertex(v);
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) {
                auto it = weights_.find({pair.first, n});
                if (it != weights_.end()) out.addWeightedEdge(n, pair.first, it->second);
                else out.addEdge(n, pair.first);
            }
        }
        return out;
    }

    std::vector<T> vertices() const {
        std::vector<T> out;
        for (const auto& pair : adjacency_) out.push_back(pair.first);
        return out;
    }

    // Every directed edge as (from, to) pairs, ordered by source
    // vertex (vertices are stored sorted) then by insertion order
    // within a vertex. An undirected edge appears as both directions,
    // and a self-loop appears once, as (v, v).
    std::vector<std::pair<T, T>> edges() const {
        std::vector<std::pair<T, T>> out;
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) out.emplace_back(pair.first, n);
        }
        return out;
    }

    std::vector<T> bfs(const T& start) const {
        std::vector<T> order;
        if (!hasVertex(start)) return order;
        std::set<T> visited;
        std::queue<T> q;
        visited.insert(start);
        q.push(start);
        while (!q.empty()) {
            T cur = q.front();
            q.pop();
            order.push_back(cur);
            for (const T& n : adjacency_.at(cur)) {
                if (!visited.count(n)) { visited.insert(n); q.push(n); }
            }
        }
        return order;
    }

    // Iterative DFS with an explicit stack; neighbours are pushed in
    // reverse so the visit order matches the recursive preorder.
    std::vector<T> dfs(const T& start) const {
        std::vector<T> order;
        if (!hasVertex(start)) return order;
        std::set<T> visited;
        std::stack<T> st;
        visited.insert(start);
        st.push(start);
        while (!st.empty()) {
            T cur = st.top();
            st.pop();
            order.push_back(cur);
            const std::vector<T>& ns = adjacency_.at(cur);
            for (auto it = ns.rbegin(); it != ns.rend(); ++it) {
                if (!visited.count(*it)) { visited.insert(*it); st.push(*it); }
            }
        }
        return order;
    }

    // Hop distances from start: the number of edges on the cheapest
    // unweighted route to every vertex — 0 for start itself, -1 for
    // vertices unreachable from start, and an empty map when start is
    // missing. The unweighted counterpart of dijkstra(): BFS layers
    // give the distances directly, without weights or a heap.
    std::map<T, int> bfsDistances(const T& start) const {
        std::map<T, int> dist;
        if (!hasVertex(start)) return dist;
        for (const T& v : vertices()) dist[v] = -1;
        dist[start] = 0;
        std::queue<T> q;
        q.push(start);
        while (!q.empty()) {
            T cur = q.front();
            q.pop();
            for (const T& n : adjacency_.at(cur)) {
                if (dist[n] == -1) {
                    dist[n] = dist[cur] + 1;
                    q.push(n);
                }
            }
        }
        return dist;
    }

    // Reachability: true when a directed path exists from start to
    // goal (a vertex always reaches itself). False when either vertex
    // is missing. A BFS from start that stops as soon as the goal is
    // reached, so it answers the question without building the full
    // traversal.
    bool hasPath(const T& start, const T& goal) const {
        if (!hasVertex(start) || !hasVertex(goal)) return false;
        if (start == goal) return true;
        std::set<T> visited;
        std::queue<T> q;
        visited.insert(start);
        q.push(start);
        while (!q.empty()) {
            T cur = q.front();
            q.pop();
            for (const T& n : adjacency_.at(cur)) {
                if (n == goal) return true;
                if (!visited.count(n)) { visited.insert(n); q.push(n); }
            }
        }
        return false;
    }

    // Topological order (Kahn's algorithm): every vertex appears
    // after all of its predecessors, so the order is a valid build /
    // dependency order for the graph. Returns an empty vector when
    // the graph has a cycle (no valid order exists) or is empty.
    // Deterministic: zero in-degree vertices are taken in sorted
    // vertex order, and neighbours are processed in insertion order.
    std::vector<T> topologicalSort() const {
        std::map<T, std::size_t> indegree;
        for (const T& v : vertices()) indegree[v] = 0;
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) ++indegree[n];
        }
        std::queue<T> q;
        for (const auto& pair : indegree) {
            if (pair.second == 0) q.push(pair.first);
        }
        std::vector<T> order;
        while (!q.empty()) {
            T cur = q.front();
            q.pop();
            order.push_back(cur);
            for (const T& n : adjacency_.at(cur)) {
                if (--indegree[n] == 0) q.push(n);
            }
        }
        // A leftover vertex means a cycle kept its in-degree above 0.
        if (order.size() != adjacency_.size()) return {};
        return order;
    }

    // Cycle check (DFS, three-colour marking): true when any directed
    // cycle exists, including a self-loop; false for an empty graph
    // or a DAG. Complements topologicalSort(), which reports a cycle
    // only as an empty order.
    bool isCyclic() const {
        std::set<T> visiting;  // on the current DFS path (grey)
        std::set<T> done;      // fully explored (black)
        for (const T& v : vertices()) {
            if (!done.count(v) && hasCycleFrom(v, visiting, done)) return true;
        }
        return false;
    }

    // Symmetry check: true when every edge has its reverse, so the
    // graph behaves as undirected even though its edges were added
    // one direction at a time — the counterpart of reverse(), which
    // builds the transpose, and of addUndirectedEdge(), which adds
    // both directions up front. A self-loop is its own reverse, and
    // an empty graph is vacuously undirected.
    bool isUndirected() const {
        for (const auto& pair : adjacency_) {
            for (const T& n : pair.second) {
                if (!hasEdge(n, pair.first)) return false;
            }
        }
        return true;
    }

    // Weakly connected components: groups of vertices joined by an
    // edge in either direction, so edge direction is ignored — a
    // vertex that only points at a group still belongs to it. Each
    // component lists its vertices in BFS order, and components come
    // out ordered by their smallest vertex (the smallest unvisited
    // vertex starts each one). An empty graph has no components; an
    // isolated vertex is a component of one.
    std::vector<std::vector<T>> connectedComponents() const {
        // Keep the vertex list in a named variable: calling
        // vertices().begin() and vertices().end() would build two
        // separate temporaries, and the range would span two buffers.
        std::vector<T> all = vertices();
        std::set<T> unvisited(all.begin(), all.end());
        std::vector<std::vector<T>> components;
        while (!unvisited.empty()) {
            T start = *unvisited.begin();
            std::vector<T> component;
            std::queue<T> q;
            unvisited.erase(start);
            q.push(start);
            while (!q.empty()) {
                T cur = q.front();
                q.pop();
                component.push_back(cur);
                // Outgoing neighbours, plus every vertex pointing at
                // cur: the undirected view of the graph.
                for (const T& n : adjacency_.at(cur)) {
                    if (unvisited.erase(n)) q.push(n);
                }
                for (const auto& pair : adjacency_) {
                    for (const T& n : pair.second) {
                        if (n == cur && unvisited.erase(pair.first)) {
                            q.push(pair.first);
                        }
                    }
                }
            }
            components.push_back(component);
        }
        return components;
    }

    // Weakly connected check: true when the whole graph is a single
    // piece — at most one weakly connected component, edge direction
    // ignored, so a one-way edge still joins its endpoints. The
    // one-line answer to connectedComponents().size() == 1, for
    // callers who only need yes or no. An empty graph and a single
    // vertex are both connected (vacuously / trivially); a graph
    // with an isolated vertex alongside others is not.
    bool isConnected() const {
        return connectedComponents().size() <= 1;
    }

    // Dijkstra's shortest-path distances from start to every vertex:
    // start maps to 0, unreachable vertices map to infinity, and a
    // missing start returns an empty map. Runs in O((V + E) log V)
    // on the min-heap; unweighted edges count as weight 1.
    std::map<T, double> dijkstra(const T& start) const {
        return dijkstraImpl(start).first;
    }

    // The cheapest route from start to goal as a vertex list
    // (start ... goal), or an empty vector when goal is unreachable
    // or either vertex is missing. A start equal to the goal returns
    // just {start}.
    std::vector<T> shortestPath(const T& start, const T& goal) const {
        std::vector<T> path;
        if (!hasVertex(start) || !hasVertex(goal)) return path;
        auto [dist, prev] = dijkstraImpl(start);
        if (dist[goal] == std::numeric_limits<double>::infinity()) return path;
        for (T cur = goal;; cur = prev[cur]) {
            path.push_back(cur);
            if (cur == start) break;
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    // The cost of the cheapest route from start to goal, without
    // building the route itself: 0 when start == goal, infinity when
    // the goal is unreachable or either vertex is missing. Cheaper
    // than shortestPath() when only the distance is needed.
    double shortestPathLength(const T& start, const T& goal) const {
        if (!hasVertex(start) || !hasVertex(goal)) {
            return std::numeric_limits<double>::infinity();
        }
        return dijkstraImpl(start).first[goal];
    }

    std::size_t vertexCount() const { return adjacency_.size(); }
    std::size_t edgeCount() const { return edgeCount_; }

private:
    // Recursive step of isCyclic(): a back edge to a vertex still on
    // the current DFS path means a cycle; a self-loop is such an edge.
    bool hasCycleFrom(const T& v, std::set<T>& visiting, std::set<T>& done) const {
        visiting.insert(v);
        for (const T& n : adjacency_.at(v)) {
            if (visiting.count(n)) return true;
            if (!done.count(n) && hasCycleFrom(n, visiting, done)) return true;
        }
        visiting.erase(v);
        done.insert(v);
        return false;
    }

    // Shared core of dijkstra() and shortestPath(): distances plus,
    // for every reached vertex except start, the previous vertex on
    // its cheapest route. Empty maps when start is not in the graph.
    std::pair<std::map<T, double>, std::map<T, T>> dijkstraImpl(const T& start) const {
        std::map<T, double> dist;
        std::map<T, T> prev;
        if (!hasVertex(start)) return {dist, prev};
        const double INF = std::numeric_limits<double>::infinity();
        for (const T& v : vertices()) dist[v] = INF;
        dist[start] = 0;
        using Entry = std::pair<double, T>;  // (distance so far, vertex)
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
        pq.push({0, start});
        while (!pq.empty()) {
            auto [d, cur] = pq.top();
            pq.pop();
            if (d > dist[cur]) continue;  // stale heap entry
            for (const T& n : adjacency_.at(cur)) {
                double via = dist[cur] + edgeWeight(cur, n);
                if (via < dist[n]) {
                    dist[n] = via;
                    prev[n] = cur;
                    pq.push({via, n});
                }
            }
        }
        return {dist, prev};
    }

public:
    std::string toString() const {
        std::ostringstream out;
        out << "{";
        bool first = true;
        for (const auto& pair : adjacency_) {
            if (!first) out << ", ";
            first = false;
            out << pair.first << ": [";
            for (std::size_t i = 0; i < pair.second.size(); ++i) {
                if (i) out << ", ";
                out << pair.second[i];
            }
            out << "]";
        }
        out << "}";
        return out.str();
    }
};
