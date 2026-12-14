# 13 · Advanced graphs

Weighted shortest paths, minimum spanning trees, Eulerian paths, strongly connected components,
bridges and articulation points. These build on [12-graphs](../12-graphs/README.md): same
representations, but now edges carry **weights** or the question is about the graph's **structure**.

## Beginner intuition

**Dijkstra** is like water spreading through pipes of different lengths from a tap: the water
reaches the nearest junction first, then the next nearest, and once water has reached a junction,
no later route can reach it sooner (pipes have no negative length). The algorithm imitates this by
always finalising the closest not-yet-finalised node.

**MST** is like a city laying the cheapest possible cable network so every house is connected:
keep picking the cheapest cable that connects something new, never one that closes a loop.

**Bridges** are the one-lane roads whose closure would cut a town in two.

**Dry run: Dijkstra from A**

```
      A --4-- B
      |       |
      1       1
      |       |
      C --2-- D
```

| Step | Pop (dist, node) | Already final? | Relaxations                             | dist A, B, C, D     |
|------|------------------|----------------|-----------------------------------------|---------------------|
| 0    | –                | –              | push (0, A)                             | 0, ∞, ∞, ∞          |
| 1    | (0, A)           | no → finalise  | B = 0+4 = 4, C = 0+1 = 1                | 0, 4, 1, ∞          |
| 2    | (1, C)           | no → finalise  | D = 1+2 = 3                             | 0, 4, 1, 3          |
| 3    | (3, D)           | no → finalise  | B = min(4, 3+1) = 4 (no change)         | 0, 4, 1, 3          |
| 4    | (4, B)           | no → finalise  | –                                       | **0, 4, 1, 3**      |

At step 2, C is the closest unfinalised node, so nothing can ever reach it cheaper than 1: any
other route would first go through B (already 4 away). That argument is the whole proof.

## Signals in the problem statement

- Weighted edges + "minimum cost / time / distance" → **Dijkstra** (non-negative) or **Bellman-Ford** (negative, or "at most k edges").
- Weights only 0 or 1 → **0-1 BFS** with a deque.
- "Distance between every pair", n ≤ ~400 → **Floyd-Warshall**.
- "Minimise the maximum edge on a path" → minimax Dijkstra, binary search + BFS, or Kruskal/DSU.
- "Connect everything as cheaply as possible" → **MST** (Prim / Kruskal).
- "Use every edge exactly once" → **Eulerian path** (Hierholzer).
- "Groups where everyone can reach everyone" in a directed graph → **SCC** (Kosaraju / Tarjan).
- "Single point of failure", "critical connection / server" → **bridges / articulation points**.
- "Is u an ancestor/prerequisite of v" for many queries → transitive closure.

## Shortest paths: which algorithm?

| Algorithm | Graph | Time | Handles negative edges? | Notes |
|---|---|---|---|---|
| BFS | unweighted | O(V + E) | – | |
| 0-1 BFS | weights 0/1 | O(V + E) | – | deque: 0-edges to front, 1-edges to back |
| Dijkstra (binary heap) | non-negative | O((V + E) log V) | **no** | single source |
| Bellman-Ford | any | O(V · E) | yes, detects negative cycles | also "at most k edges" |
| SPFA | any | O(V · E) worst | yes | queue-based Bellman-Ford; average faster, worst the same |
| Floyd-Warshall | any (no neg. cycles) | O(V³) | yes | all pairs, dense, tiny code |
| DAG relaxation | DAG | O(V + E) | yes | relax in topological order; also longest path |

## Templates

### Dijkstra

```cpp
vector<long long> dijkstra(const vector<vector<pair<int,int>>>& adj, int src) {
    vector<long long> dist(adj.size(), LLONG_MAX);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;                       // stale entry (lazy deletion)
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
    }
    return dist;
}
```

Minimax variant (778, 1631): replace `d + w` with `max(d, w)`.

### 0-1 BFS

```cpp
deque<int> dq; dist[src] = 0; dq.push_back(src);
while (!dq.empty()) {
    int u = dq.front(); dq.pop_front();
    for (auto [v, w] : adj[u]) if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        w == 0 ? dq.push_front(v) : dq.push_back(v);
    }
}
```

### Bellman-Ford (with k-edge limit and negative-cycle check)

```cpp
vector<long long> dist(n, INF); dist[src] = 0;
for (int round = 0; round < n - 1; ++round) {            // or k+1 rounds for "at most k stops"
    auto prev = dist;                                    // snapshot only needed for the k-limit
    for (auto& [u, v, w] : edges) if (prev[u] != INF && prev[u] + w < dist[v]) dist[v] = prev[u] + w;
}
// One more round: if anything still improves, a negative cycle is reachable.
```

### Floyd-Warshall

```cpp
for (int k = 0; k < n; ++k)              // k MUST be the outer loop
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);   // INF chosen so INF + INF does not overflow
// d[i][i] < 0 afterwards  <=>  i lies on a negative cycle
```

### Minimum spanning tree

```cpp
// Kruskal: O(E log E). Sort edges, take each edge that joins two DSU components.
sort(edges.begin(), edges.end());                        // (w, u, v)
for (auto& [w, u, v] : edges) if (dsu.unite(u, v)) total += w;

// Prim (heap): O(E log V), good for sparse graphs given as adjacency lists.
vector<bool> in(n); priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq; pq.push({0, 0});
while (!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if (in[u]) continue;
    in[u] = true; total += w;
    for (auto [v, c] : adj[u]) if (!in[v]) pq.push({c, v});
}
// Prim (array): O(V^2), best for dense / complete graphs (see 1584).
```

Both are correct by the **cut property**: the lightest edge crossing any cut is in some MST.
**Cycle property**: the heaviest edge on any cycle is in no MST (if unique).

### Eulerian path (Hierholzer)

Exists in a directed graph iff it is connected (ignoring isolated nodes) and every node has
in = out, except possibly one start (out = in + 1) and one end (in = out + 1).
Undirected: 0 or 2 vertices of odd degree.

```cpp
vector<int> st{start}, path;
while (!st.empty()) {
    int u = st.back();
    if (!adj[u].empty()) { int v = adj[u].back(); adj[u].pop_back(); st.push_back(v); }
    else { path.push_back(u); st.pop_back(); }
}
reverse(path.begin(), path.end());                       // path.size() == E + 1 if a path exists
```

### Strongly connected components

**Kosaraju** (two passes, easy to remember):

```cpp
// 1) DFS on G, push vertices in order of finish time.
// 2) DFS on the reversed graph in decreasing finish time; each DFS tree is one SCC.
void dfs1(int u) { seen[u] = 1; for (int v : g[u]) if (!seen[v]) dfs1(v); order.push_back(u); }
void dfs2(int u, int c) { comp[u] = c; for (int v : rg[u]) if (comp[v] == -1) dfs2(v, c); }
// for u in reverse(order): if comp[u] == -1: dfs2(u, numComp++)
```

**Tarjan** (one pass): keep `tin`, `low` and a stack of vertices; when `low[u] == tin[u]` after
exploring u, pop the stack down to u: that is one SCC. Only take `low` from vertices still on the stack.

The SCCs contracted to single nodes form a DAG (the **condensation**), which is often the real
problem: e.g. 2-SAT, "minimum edges to make strongly connected", reachability queries.

### Bridges and articulation points (undirected, Tarjan low-link)

```cpp
void dfs(int u, int parentEdge) {
    tin[u] = low[u] = timer++;
    int children = 0;
    for (auto [v, id] : adj[u]) {
        if (id == parentEdge) continue;
        if (tin[v] != -1) low[u] = min(low[u], tin[v]);         // back edge
        else {
            dfs(v, id); ++children;
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) bridges.push_back({u, v});       // bridge
            if (parentEdge != -1 && low[v] >= tin[u]) isCut[u] = true;   // articulation point
        }
    }
    if (parentEdge == -1 && children > 1) isCut[u] = true;       // root rule
}
```

Note the strict `>` for bridges and `>=` for articulation points.

## Complexity summary

| Task | Algorithm | Time |
|---|---|---|
| SSSP, non-negative | Dijkstra | O((V + E) log V) |
| SSSP, 0/1 weights | 0-1 BFS | O(V + E) |
| SSSP, negative edges | Bellman-Ford | O(V · E) |
| APSP | Floyd-Warshall | O(V³) |
| MST | Kruskal / Prim | O(E log E) / O(E log V) or O(V²) |
| Euler path | Hierholzer | O(E) (+ sorting for lexicographic order) |
| SCC | Kosaraju / Tarjan | O(V + E) |
| Bridges / cut vertices | Tarjan low-link | O(V + E) |

## Common pitfalls

- Dijkstra with negative edges: silently wrong. Dijkstra with "at most k edges": also wrong (787).
- Not skipping stale heap entries (`if (d > dist[u]) continue;`) → much slower, sometimes wrong for minimax.
- `INT_MAX + w` overflow: check `dist[u] != INF` first, or use `long long` and a safe INF like `1e18`.
- Floyd-Warshall with the k loop inside: incorrect results.
- Bellman-Ford with a k-limit relaxing in place instead of from a snapshot.
- Bridges with parallel edges: skip the parent **edge id**, not the parent vertex.
- Recursion depth in Tarjan/Kosaraju on 10^5–10^6 nodes: convert to iterative or increase the stack.
- Kruskal on a disconnected graph: you get a spanning forest; check `used == n - 1`.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 743 | [Network Delay Time](https://leetcode.com/problems/network-delay-time/) | Medium | [0743](problems/0743-network-delay-time.cpp) | Dijkstra, answer = max distance |
| 1584 | [Min Cost to Connect All Points](https://leetcode.com/problems/min-cost-to-connect-all-points/) | Medium | [1584](problems/1584-min-cost-to-connect-all-points.cpp) | MST: O(V²) Prim and Kruskal + DSU |
| 787 | [Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | Medium | [0787](problems/0787-cheapest-flights-within-k-stops.cpp) | k+1 rounds of Bellman-Ford on a snapshot |
| 778 | [Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/) | Hard | [0778](problems/0778-swim-in-rising-water.cpp) | Minimax Dijkstra |
| 332 | [Reconstruct Itinerary](https://leetcode.com/problems/reconstruct-itinerary/) | Hard | [0332](problems/0332-reconstruct-itinerary.cpp) | Hierholzer, smallest destination first |
| 1631 | [Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/) | Medium | [1631](problems/1631-path-with-minimum-effort.cpp) | Minimax Dijkstra on edge differences |
| 1334 | [Find the City With the Smallest Number of Neighbors at a Threshold Distance](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/) | Medium | [1334](problems/1334-find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance.cpp) | Floyd-Warshall, count, tie → larger index |
| 1192 | [Critical Connections in a Network](https://leetcode.com/problems/critical-connections-in-a-network/) | Hard | [1192](problems/1192-critical-connections-in-a-network.cpp) | Tarjan bridges: `low[v] > tin[u]` |
| 1462 | [Course Schedule IV](https://leetcode.com/problems/course-schedule-iv/) | Medium | [1462](problems/1462-course-schedule-iv.cpp) | Transitive closure via topo order + bitsets |

## Practice ladder

1. [CSES 1671 – Shortest Routes I](https://cses.fi/problemset/task/1671) (Dijkstra)
2. [LeetCode 1514 – Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/)
3. [CSES 1672 – Shortest Routes II](https://cses.fi/problemset/task/1672) (Floyd-Warshall)
4. [CSES 1675 – Road Reparation](https://cses.fi/problemset/task/1675) (MST)
5. [LeetCode 1368 – Minimum Cost to Make at Least One Valid Path in a Grid](https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/) (0-1 BFS)
6. [CSES 1673 – High Score](https://cses.fi/problemset/task/1673) (Bellman-Ford, negative cycles)
7. [CSES 1197 – Cycle Finding](https://cses.fi/problemset/task/1197) (print a negative cycle)
8. [CSES 1683 – Planets and Kingdoms](https://cses.fi/problemset/task/1683) (SCC)
9. [CSES 1691 – Mail Delivery](https://cses.fi/problemset/task/1691) (Euler circuit)
10. [Codeforces 20C – Dijkstra?](https://codeforces.com/problemset/problem/20/C) (Dijkstra with path output)

## Interview Q&A

**Q1. Why does Dijkstra fail with negative edges?**
It finalises a node when it is popped, assuming no later path can be shorter. A negative edge
discovered later can make a path through an unfinalised node cheaper than a finalised distance.

**Q2. Dijkstra's complexity with a binary heap vs a Fibonacci heap vs an array?**
Binary heap with lazy deletion: O((V + E) log V). Fibonacci heap: O(E + V log V) (theory).
Plain array scan: O(V²), which is better for dense graphs where E ≈ V².

**Q3. When would you use Bellman-Ford instead of Dijkstra?**
Negative edge weights, negative-cycle detection (arbitrage), a cap on the number of edges, or
distributed settings (distance-vector routing is Bellman-Ford).

**Q4. Prim or Kruskal?**
Kruskal for sparse graphs or when edges come as a list (sort + DSU). Prim with a heap for adjacency
lists; Prim with an O(V²) array for dense/complete graphs such as "all points in the plane".

**Q5. Is the MST unique? Does it give shortest paths?**
Unique if all edge weights are distinct. No: an MST minimises total weight, not the path between
two specific nodes; the MST path between two nodes does, however, minimise the maximum edge on the
path (the minimax / bottleneck path), which is why Kruskal + DSU solves 778 and 1631 too.

**Q6. Explain `low` in Tarjan's algorithm.**
`low[u]` is the earliest discovery time reachable from u's DFS subtree using tree edges downward and
at most one back edge. If a child's subtree cannot reach above u (`low[v] > tin[u]`), the edge u–v
is the only connection: a bridge.

**Q7. How do you find strongly connected components, and why does Kosaraju work?**
Run DFS to get finish order; then DFS on the reversed graph in decreasing finish time. The node
that finishes last lies in a "source" SCC of the condensation; in the reversed graph that SCC is a
sink, so the second DFS from it cannot leak into other components.

**Q8. How do you handle shortest paths with an extra state (k stops, fuel, keys)?**
Run Dijkstra/BFS on the product graph (node, state). Its size is V × |states|; keep it in mind
when quoting complexity.

**Q9. Floyd-Warshall loop order: why must k be outermost?**
The DP is over "allowed intermediate nodes 0..k". All pairs must be updated for intermediate k
before k+1 is considered; moving k inside breaks the invariant.

## Follow-ups Google likes

- Return the actual path (store predecessors; for Floyd store `next[i][j]`).
- Real road networks: A* with a consistent heuristic (straight-line distance), bidirectional
  Dijkstra, contraction hierarchies for repeated queries.
- Edge weights change over time (dynamic graphs) or the graph is too large for one machine.
- K shortest paths (Yen's algorithm), or the second-best MST.
- Detect arbitrage in currency exchange (log-weights + Bellman-Ford negative cycle).
- Articulation points (critical *servers*, not links) and biconnected components.
