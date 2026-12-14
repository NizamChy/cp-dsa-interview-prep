/*
 * Template : Minimum spanning tree / forest with Kruskal (sort edges + DSU)
 *
 * Usage    : vector<WEdge> edges{{w, u, v}, ...};
 *            MSTResult r = kruskal(n, edges);
 *            r.weight      -> total weight of the minimum spanning forest
 *            r.used        -> the chosen edges
 *            r.connected   -> true iff the graph is connected (forest is a single tree)
 * Idea     : Cut property: the lightest edge crossing any cut belongs to some MST. Process edges by
 *            increasing weight and keep an edge iff it joins two different DSU components.
 * When     : Min Cost to Connect All Points (LeetCode 1584), network/cable design, "maximum spanning tree"
 *            (sort descending), minimax path between two vertices (it lies on the MST).
 *            Dense graph with n <= ~5000 and all pairs as edges -> O(n^2) Prim is better than O(n^2 log n).
 * Complexity: O(m log m) time, O(n + m) memory.
 */
#include <bits/stdc++.h>
using namespace std;

struct WEdge {
    long long w;
    int u, v;
};

struct MSTResult {
    long long weight;
    vector<WEdge> used;
    bool connected;
};

struct KruskalDSU {
    vector<int> p;
    explicit KruskalDSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

MSTResult kruskal(int n, vector<WEdge> edges) {
    sort(edges.begin(), edges.end(), [](const WEdge& a, const WEdge& b) { return a.w < b.w; });
    KruskalDSU d(n);
    MSTResult res{0, {}, false};
    for (const WEdge& e : edges)
        if (d.unite(e.u, e.v)) {
            res.weight += e.w;
            res.used.push_back(e);
        }
    res.connected = (int)res.used.size() == n - 1 || n == 0;
    return res;
}

// O(n^2) Prim on an adjacency matrix, used here as the brute-force reference (graph must be connected).
long long primDense(int n, const vector<WEdge>& edges) {
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> w(n, vector<long long>(n, INF));
    for (const WEdge& e : edges) {
        w[e.u][e.v] = min(w[e.u][e.v], e.w);
        w[e.v][e.u] = min(w[e.v][e.u], e.w);
    }
    vector<long long> best(n, INF);
    vector<bool> in(n, false);
    best[0] = 0;
    long long total = 0;
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!in[v] && (u == -1 || best[v] < best[u])) u = v;
        in[u] = true;
        total += best[u];
        for (int v = 0; v < n; v++)
            if (!in[v]) best[v] = min(best[v], w[u][v]);
    }
    return total;
}

int main() {
    // Hand test
    {
        vector<WEdge> edges{{10, 0, 1}, {6, 0, 2}, {5, 0, 3}, {15, 1, 3}, {4, 2, 3}};
        MSTResult r = kruskal(4, edges);
        assert(r.weight == 19);  // 4 + 5 + 10
        assert(r.connected && r.used.size() == 3);
    }
    // Disconnected graph -> forest
    {
        vector<WEdge> edges{{3, 0, 1}, {1, 2, 3}};
        MSTResult r = kruskal(4, edges);
        assert(r.weight == 4 && !r.connected);
    }
    // Random connected graphs against Prim
    mt19937 rng(97);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 10 + 1, extra = rng() % 20;
        vector<WEdge> edges;
        for (int v = 1; v < n; v++) edges.push_back({(long long)(rng() % 50), (int)(rng() % v), v});  // spanning tree
        for (int e = 0; e < extra; e++) edges.push_back({(long long)(rng() % 50), (int)(rng() % n), (int)(rng() % n)});
        MSTResult r = kruskal(n, edges);
        assert(r.connected);
        assert(r.weight == primDense(n, edges));
    }
    cout << "mst-kruskal: OK\n";
    return 0;
}
