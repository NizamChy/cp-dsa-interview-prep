# 12 · Graphs

A graph is a set of **vertices** (nodes) joined by **edges**. Edges may be directed or undirected,
weighted or unweighted. Trees, grids, word puzzles, course prerequisites and social networks are
all graphs in disguise; the first step of every problem here is to say out loud **what the nodes
are and what the edges are**.

## Beginner intuition

Think of a city map. Intersections are nodes and streets are edges (one-way streets are directed
edges). **BFS** is like dropping a stone in a pond: the ripple reaches everything 1 block away,
then 2 blocks, then 3, so the first time the ripple touches a place you know the shortest number of
blocks to it. **DFS** is like exploring a cave with a torch: follow one tunnel as deep as it goes,
then come back and try the next one. Union-Find is like a set of clubs that merge: you can ask
"are these two people in the same club?" almost instantly.

**Dry run: BFS on a grid, shortest steps from S to T (4 directions, `#` is a wall)**

```
S . #        distances found:   0 1 #
. # .                            1 # 5
. . T                            2 3 4  <- T reached at distance 4
```

| Round | Queue at start (row,col)  | Cells discovered (distance)      |
|-------|---------------------------|----------------------------------|
| 0     | (empty)                   | push start (0,0)=0               |
| 1     | (0,0)                     | (1,0)=1, (0,1)=1                 |
| 2     | (1,0), (0,1)              | (2,0)=2   ((0,1) has no new cell) |
| 3     | (2,0)                     | (2,1)=3                          |
| 4     | (2,1)                     | (2,2)=4  = T, stop               |

Every cell is put in the queue once, when it is first seen, so the work is O(rows × cols).

## Signals in the problem statement

- Explicit: "nodes and edges", "connections", "network", "prerequisites", "friends", "flights".
- Grids: "islands", "regions", "spread", "rot", "flood", "maze", "shortest path in a matrix".
- "minimum number of steps/moves/transformations" with equal-cost moves → **BFS**.
- "can all tasks be finished", "order to take courses", "dependency" → **topological sort**.
- "are these connected", "number of groups", "redundant edge", incremental connections → **Union-Find**.
- "split into two groups with no conflict" → **bipartite / 2-colouring**.
- "spreads from several places at once" → **multi-source BFS**.

## Representations: adjacency list vs matrix

| | Adjacency list `vector<vector<int>> adj(n)` | Adjacency matrix `vector<vector<int>> m(n, vector<int>(n))` |
|---|---|---|
| Memory | O(V + E) | O(V²) |
| "Is (u, v) an edge?" | O(deg u) | O(1) |
| Iterate neighbours | O(deg u) | O(V) |
| Best for | sparse graphs (almost all interview graphs) | dense graphs, V ≤ ~2000, Floyd–Warshall |

Grids are graphs with **implicit** edges: never build an adjacency list, use direction arrays.

```cpp
const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};     // 8 directions: loop dr, dc in {-1,0,1}
for (int d = 0; d < 4; ++d) {
    int nr = r + dr[d], nc = c + dc[d];
    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;  // bounds first
    if (grid[nr][nc] == WALL || seen[nr][nc]) continue;
    ...
}
```

## Templates

### BFS (shortest path in an unweighted graph)

```cpp
vector<int> bfs(const vector<vector<int>>& adj, int src) {
    vector<int> dist(adj.size(), -1);
    queue<int> q; q.push(src); dist[src] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }  // mark on push
    }
    return dist;
}
```

**Multi-source BFS**: push every source with distance 0 before the loop. Each cell then gets the
distance to its *nearest* source (rotting oranges, walls and gates, 01-matrix).

### DFS (iterative, to avoid stack overflow on big grids)

```cpp
vector<int> st{src}; seen[src] = true;
while (!st.empty()) {
    int u = st.back(); st.pop_back();
    for (int v : adj[u]) if (!seen[v]) { seen[v] = true; st.push_back(v); }
}
```

### Topological sort — Kahn (BFS on in-degrees)

```cpp
vector<int> indeg(n); for (int u = 0; u < n; ++u) for (int v : adj[u]) indeg[v]++;
queue<int> q; for (int u = 0; u < n; ++u) if (!indeg[u]) q.push(u);
vector<int> order;
while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u);
                     for (int v : adj[u]) if (--indeg[v] == 0) q.push(v); }
bool hasCycle = (int)order.size() < n;
```

### Topological sort — DFS with three colours

```cpp
// 0 = white (unvisited), 1 = gray (on current path), 2 = black (done)
bool dfs(int u) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return false;            // back edge -> directed cycle
        if (color[v] == 0 && !dfs(v)) return false;
    }
    color[u] = 2; order.push_back(u);               // post-order
    return true;
}
// reverse(order) is a topological order
```

### Union-Find (path compression + union by size)

```cpp
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;                    // already connected (undirected cycle!)
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};
```

With both optimisations each operation is O(α(n)) amortised (α ≤ 4 for any practical n).

### Cycle detection cheat sheet

| Graph | Method | Cycle when |
|---|---|---|
| Undirected | DFS with parent | reaching a visited node that is not the parent |
| Undirected | Union-Find | `unite(u, v)` returns false |
| Directed | DFS colours | reaching a **gray** node |
| Directed | Kahn | fewer than n nodes popped |

### Bipartite check

BFS/DFS 2-colouring; conflict (same colour on both ends of an edge) ⇔ odd cycle ⇔ not bipartite.

## Complexity

| Algorithm | Time | Space |
|---|---|---|
| BFS / DFS (adjacency list) | O(V + E) | O(V) |
| BFS / DFS on R×C grid | O(R·C) | O(R·C) |
| Topological sort | O(V + E) | O(V) |
| Union-Find, m operations | O(m · α(n)) | O(n) |

## Common pitfalls

- Marking visited when **popping** instead of when **pushing** → nodes enqueued many times (TLE).
- Wrong edge direction for prerequisites (`[a, b]` usually means b → a).
- Forgetting disconnected components: loop over all nodes as possible starts.
- Recursive DFS on a 10^5-node chain or a 1000×1000 grid can overflow the stack; use iteration.
- In directed graphs, "visited" is not enough for cycle detection: you need the gray/black distinction.
- Union-Find without path compression or union by size degenerates to O(n) per find.
- Mutating the input grid as the visited marker: fine, but say it out loud (or copy).

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 200 | [Number of Islands](https://leetcode.com/problems/number-of-islands/) | Medium | [0200](problems/0200-number-of-islands.cpp) | Count flood fills |
| 133 | [Clone Graph](https://leetcode.com/problems/clone-graph/) | Medium | [0133](problems/0133-clone-graph.cpp) | BFS + old→new map doubles as visited |
| 695 | [Max Area of Island](https://leetcode.com/problems/max-area-of-island/) | Medium | [0695](problems/0695-max-area-of-island.cpp) | Flood fill returns size |
| 417 | [Pacific Atlantic Water Flow](https://leetcode.com/problems/pacific-atlantic-water-flow/) | Medium | [0417](problems/0417-pacific-atlantic-water-flow.cpp) | Reverse BFS uphill from each ocean, intersect |
| 130 | [Surrounded Regions](https://leetcode.com/problems/surrounded-regions/) | Medium | [0130](problems/0130-surrounded-regions.cpp) | Mark border-connected O's as safe |
| 994 | [Rotting Oranges](https://leetcode.com/problems/rotting-oranges/) | Medium | [0994](problems/0994-rotting-oranges.cpp) | Multi-source BFS, levels = minutes |
| 207 | [Course Schedule](https://leetcode.com/problems/course-schedule/) | Medium | [0207](problems/0207-course-schedule.cpp) | Kahn: all nodes popped ⇔ no cycle |
| 210 | [Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) | Medium | [0210](problems/0210-course-schedule-ii.cpp) | DFS colours, reverse post-order |
| 684 | [Redundant Connection](https://leetcode.com/problems/redundant-connection/) | Medium | [0684](problems/0684-redundant-connection.cpp) | First edge inside one DSU set |
| 547 | [Number of Provinces](https://leetcode.com/problems/number-of-provinces/) | Medium | [0547](problems/0547-number-of-provinces.cpp) | n − successful unions |
| 127 | [Word Ladder](https://leetcode.com/problems/word-ladder/) | Hard | [0127](problems/0127-word-ladder.cpp) | BFS, neighbours by 26·L mutations |
| 785 | [Is Graph Bipartite?](https://leetcode.com/problems/is-graph-bipartite/) | Medium | [0785](problems/0785-is-graph-bipartite.cpp) | 2-colouring per component |
| 1091 | [Shortest Path in Binary Matrix](https://leetcode.com/problems/shortest-path-in-binary-matrix/) | Medium | [1091](problems/1091-shortest-path-in-binary-matrix.cpp) | 8-direction grid BFS |

## Practice ladder

1. [LeetCode 733 – Flood Fill](https://leetcode.com/problems/flood-fill/)
2. [LeetCode 1971 – Find if Path Exists in Graph](https://leetcode.com/problems/find-if-path-exists-in-graph/)
3. [CSES 1192 – Counting Rooms](https://cses.fi/problemset/task/1192)
4. [CSES 1193 – Labyrinth](https://cses.fi/problemset/task/1193) (BFS + path reconstruction)
5. [CSES 1666 – Building Roads](https://cses.fi/problemset/task/1666)
6. [LeetCode 542 – 01 Matrix](https://leetcode.com/problems/01-matrix/) (multi-source BFS)
7. [CSES 1668 – Building Teams](https://cses.fi/problemset/task/1668) (bipartite)
8. [CSES 1679 – Course Schedule](https://cses.fi/problemset/task/1679) (topological order)
9. [CSES 1676 – Road Construction](https://cses.fi/problemset/task/1676) (DSU with sizes)
10. [Codeforces 510C – Fox And Names](https://codeforces.com/problemset/problem/510/C) (build the graph, then topo sort)

## Interview Q&A

**Q1. BFS or DFS: which one and why?**
BFS for shortest paths when every edge costs the same, and for "minimum steps". DFS for exhaustive
exploration, connectivity, cycle detection, topological order, and when the path itself matters.
For plain connectivity either works; pick BFS on huge grids to avoid recursion depth.

**Q2. Why must BFS mark nodes when they are enqueued?**
Otherwise a node can be pushed once per incoming edge before it is popped, blowing up the queue
to O(E) duplicates and possibly assigning a non-shortest distance.

**Q3. How do you detect a cycle in a directed vs an undirected graph?**
Directed: DFS with three colours (an edge to a gray node is a back edge), or Kahn's algorithm
leaving nodes unprocessed. Undirected: DFS ignoring the edge to the parent, or Union-Find reporting
that both ends are already connected.

**Q4. Kahn's algorithm vs DFS for topological sort?**
Both O(V + E). Kahn is iterative, detects cycles by counting, and naturally gives "levels"
(parallel scheduling, or lexicographically smallest order with a min-heap). DFS is shorter to write
but recursive. Use Kahn when you also need the number of semesters / layers.

**Q5. What do path compression and union by size each buy you?**
Union by size keeps trees O(log n) tall on its own; path compression flattens trees on every
find. Together they give O(α(n)) amortised, effectively constant.

**Q6. Union-Find or BFS/DFS for connected components?**
Static graph, one query: either, BFS/DFS is simpler. Edges arriving online, or many
"are u and v connected?" queries interleaved with additions: Union-Find. Edge deletions break
plain Union-Find (process offline in reverse, or use other structures).

**Q7. How would you make Word Ladder faster?**
Bidirectional BFS from both ends, expanding the smaller frontier each round: it explores roughly
b^(d/2) twice instead of b^d. Also precompute wildcard buckets (`h*t`) when the dictionary is
queried many times.

**Q8. The grid is 10^5 × 10^5 / does not fit in memory. What changes?**
Process in row stripes keeping only the boundary state (component labels on the last row, merged
with Union-Find), or distribute by tiles and merge components that touch tile borders.

**Q9. How would you count islands if land cells are added one at a time (LC 305)?**
Union-Find over cells: each added cell is a new component, then unite with land neighbours,
decrementing the count on each successful union. O(α) per addition.

## Follow-ups Google likes

- Return the actual path, not just its length (store parent pointers during BFS).
- Weighted edges → Dijkstra / 0-1 BFS (see `13-advanced-graphs`).
- Dynamic graph: edges added over time (Union-Find), or queries interleaved with updates.
- Very large graph across machines: BFS by frontier in rounds (Pregel / MapReduce style).
- Count the number of distinct island **shapes** (normalise the coordinates of each component).
- Minimum number of courses per semester / parallel build steps (Kahn by levels).
