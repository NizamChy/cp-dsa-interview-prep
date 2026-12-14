/*
 * Template : Lowest common ancestor with binary lifting (+ k-th ancestor and path length)
 *
 * Usage    : vector<vector<int>> adj(n);   // undirected tree edges
 *            LCA t(adj, root);
 *            t.lca(u, v);            // lowest common ancestor
 *            t.kthAncestor(v, k);    // k steps up from v, -1 if above the root
 *            t.pathLength(u, v);     // number of edges on the u-v path
 * Idea     : up[j][v] = 2^j-th ancestor of v. Lift the deeper vertex to the same depth, then lift both
 *            while their 2^j-th ancestors differ; the parent of either is the LCA.
 * When     : Distance queries on trees, path aggregation (store min/max/sum alongside up[][]),
 *            LeetCode 236 / 1483 (Kth Ancestor of a Tree Node).
 * Complexity: O(n log n) build and memory, O(log n) per query. BFS build, so no recursion depth issues.
 */
#include <bits/stdc++.h>
using namespace std;

struct LCA {
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;

    LCA(const vector<vector<int>>& adj, int root = 0) : n((int)adj.size()) {
        LOG = 1;
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vector<int>(n, root));
        depth.assign(n, 0);
        vector<int> order{root};
        vector<bool> seen(n, false);
        seen[root] = true;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int v : adj[u])
                if (!seen[v]) {
                    seen[v] = true;
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order.push_back(v);
                }
        }
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }

    int kthAncestor(int v, int k) const {
        if (k > depth[v]) return -1;
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }

    int lca(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        a = kthAncestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--)
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        return up[0][a];
    }

    int pathLength(int a, int b) const { return depth[a] + depth[b] - 2 * depth[lca(a, b)]; }
};

int main() {
    // Hand test, rooted at 0. Children: 0 -> {1, 2}, 1 -> {3, 4}, 4 -> {5}, 2 -> {6}
    {
        vector<vector<int>> adj(7);
        int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}, {2, 6}};
        for (auto& e : edges) adj[e[0]].push_back(e[1]), adj[e[1]].push_back(e[0]);
        LCA t(adj, 0);
        assert(t.lca(3, 5) == 1);
        assert(t.lca(5, 6) == 0);
        assert(t.lca(4, 5) == 4);
        assert(t.lca(2, 2) == 2);
        assert(t.pathLength(3, 6) == 4);
        assert(t.kthAncestor(5, 2) == 1);
        assert(t.kthAncestor(5, 3) == 0);
        assert(t.kthAncestor(5, 4) == -1);
    }
    // Single vertex
    {
        vector<vector<int>> adj(1);
        LCA t(adj, 0);
        assert(t.lca(0, 0) == 0 && t.kthAncestor(0, 0) == 0 && t.kthAncestor(0, 1) == -1);
    }
    // Random trees against naive parent walking
    mt19937 rng(161803);
    for (int iter = 0; iter < 50; iter++) {
        int n = rng() % 200 + 1;
        vector<int> par(n, -1), dep(n, 0);
        vector<vector<int>> adj(n);
        for (int v = 1; v < n; v++) {
            par[v] = rng() % v;
            dep[v] = dep[par[v]] + 1;
            adj[v].push_back(par[v]);
            adj[par[v]].push_back(v);
        }
        LCA t(adj, 0);
        for (int q = 0; q < 300; q++) {
            int a = rng() % n, b = rng() % n;
            int x = a, y = b;
            while (dep[x] > dep[y]) x = par[x];
            while (dep[y] > dep[x]) y = par[y];
            while (x != y) x = par[x], y = par[y];
            assert(t.lca(a, b) == x);
            assert(t.pathLength(a, b) == dep[a] + dep[b] - 2 * dep[x]);
            int k = rng() % (n + 1), z = a;
            for (int s = 0; s < k && z != -1; s++) z = par[z];
            assert(t.kthAncestor(a, k) == z);
        }
    }
    cout << "lca-binary-lifting: OK\n";
    return 0;
}
