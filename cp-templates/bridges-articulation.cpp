/*
 * Template : Bridges and articulation points (cut vertices) in an undirected graph, Tarjan low-link
 *
 * Usage    : BridgesAP b(n);  int id = b.addEdge(u, v);  b.run();
 *            b.isBridge[id]   -> removing edge id disconnects its endpoints
 *            b.isCut[v]       -> removing vertex v increases the number of connected components
 * Idea     : tin[u] = DFS entry time, low[u] = smallest tin reachable from u's subtree using at most one
 *            back edge. Tree edge (u, v) is a bridge iff low[v] > tin[u].
 *            Non-root u is a cut vertex iff some child v has low[v] >= tin[u];
 *            the root is a cut vertex iff it has >= 2 DFS children.
 * When     : Critical Connections in a Network (LeetCode 1192), single points of failure,
 *            2-edge-connected components (remove bridges, then flood fill).
 * Complexity: O(n + m). Handles parallel edges and self-loops (skips the parent EDGE id, not parent vertex).
 */
#include <bits/stdc++.h>
using namespace std;

struct BridgesAP {
    int n, timer = 0;
    vector<vector<pair<int, int>>> g;  // (neighbour, edge id)
    vector<pair<int, int>> edges;
    vector<int> tin, low;
    vector<bool> isBridge, isCut;

    explicit BridgesAP(int n_) : n(n_), g(n_) {}

    int addEdge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        g[u].push_back({v, id});
        g[v].push_back({u, id});
        return id;
    }

    void dfs(int u, int parentEdge) {
        tin[u] = low[u] = timer++;
        int children = 0;
        for (auto [v, id] : g[u]) {
            if (id == parentEdge) continue;
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);  // back edge
            } else {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                children++;
                if (low[v] > tin[u]) isBridge[id] = true;
                if (parentEdge != -1 && low[v] >= tin[u]) isCut[u] = true;
            }
        }
        if (parentEdge == -1 && children > 1) isCut[u] = true;
    }

    void run() {
        timer = 0;
        tin.assign(n, -1);
        low.assign(n, 0);
        isBridge.assign(edges.size(), false);
        isCut.assign(n, false);
        for (int i = 0; i < n; i++)
            if (tin[i] == -1) dfs(i, -1);
    }
};

// Brute force helper: number of connected components, ignoring one vertex and/or one edge.
int countComponents(int n, const vector<pair<int, int>>& edges, int skipVertex, int skipEdge) {
    vector<int> label(n);
    iota(label.begin(), label.end(), 0);
    function<int(int)> root = [&](int x) { return label[x] == x ? x : label[x] = root(label[x]); };
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        if (i == skipEdge || u == skipVertex || v == skipVertex) continue;
        label[root(u)] = root(v);
    }
    int comps = 0;
    for (int x = 0; x < n; x++)
        if (x != skipVertex && root(x) == x) comps++;
    return comps;
}

int main() {
    // Hand test: triangle 0-1-2, bridge 1-3, path 3-4-5, and a parallel edge 4=5
    {
        BridgesAP b(6);
        b.addEdge(0, 1);
        b.addEdge(1, 2);
        b.addEdge(2, 0);
        int e13 = b.addEdge(1, 3);
        int e34 = b.addEdge(3, 4);
        int e45a = b.addEdge(4, 5);
        int e45b = b.addEdge(4, 5);
        b.run();
        assert(b.isBridge[e13] && b.isBridge[e34]);
        assert(!b.isBridge[e45a] && !b.isBridge[e45b]);
        assert(!b.isBridge[0] && !b.isBridge[1] && !b.isBridge[2]);
        assert(b.isCut[1] && b.isCut[3] && b.isCut[4]);
        assert(!b.isCut[0] && !b.isCut[2] && !b.isCut[5]);
    }
    // Random test against brute force (remove each edge / vertex and count components)
    mt19937 rng(2718);
    for (int iter = 0; iter < 500; iter++) {
        int n = rng() % 8 + 1, m = rng() % 12;
        BridgesAP b(n);
        for (int e = 0; e < m; e++) b.addEdge(rng() % n, rng() % n);  // self-loops and multi-edges allowed
        b.run();
        int base = countComponents(n, b.edges, -1, -1);
        for (int e = 0; e < m; e++) assert(b.isBridge[e] == (countComponents(n, b.edges, -1, e) > base));
        for (int v = 0; v < n; v++) assert(b.isCut[v] == (countComponents(n, b.edges, v, -1) > base));
    }
    cout << "bridges-articulation: OK\n";
    return 0;
}
