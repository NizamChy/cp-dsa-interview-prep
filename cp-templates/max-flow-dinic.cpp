/*
 * Template : Maximum flow with Dinic's algorithm (+ minimum cut)
 *
 * Usage    : Dinic g(n);  int id = g.addEdge(u, v, cap);   // directed; for undirected add two edges
 *            long long f = g.maxFlow(s, t);
 *            g.flowOn(id)            -> flow pushed through edge id
 *            g.minCutSide(s)         -> after maxFlow: vertices reachable from s in the residual graph;
 *                                       edges from that side to the other side form a minimum cut
 * Modelling: bipartite matching (source -> left cap 1, left -> right cap 1, right -> sink cap 1),
 *            vertex capacities (split v into v_in -> v_out), edge-disjoint paths (cap 1),
 *            project selection / closure (min cut), assignment with capacities.
 * Complexity: O(V^2 E) in general, O(E sqrt V) for unit-capacity bipartite graphs. Fast in practice.
 */
#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to;
        long long cap;  // residual capacity; the reverse edge is stored at index id ^ 1
    };
    int n;
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> level, it;

    explicit Dinic(int n_) : n(n_), g(n_) {}

    int addEdge(int u, int v, long long cap) {
        g[u].push_back((int)e.size());
        e.push_back({v, cap});
        g[v].push_back((int)e.size());
        e.push_back({u, 0});
        return (int)e.size() - 2;
    }

    bool bfs(int s, int t) {
        level.assign(n, -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : g[u])
                if (e[id].cap > 0 && level[e[id].to] < 0) {
                    level[e[id].to] = level[u] + 1;
                    q.push(e[id].to);
                }
        }
        return level[t] >= 0;
    }

    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = it[u]; i < (int)g[u].size(); i++) {
            int id = g[u][i], v = e[id].to;
            if (e[id].cap > 0 && level[v] == level[u] + 1) {
                long long pushed = dfs(v, t, min(f, e[id].cap));
                if (pushed > 0) {
                    e[id].cap -= pushed;
                    e[id ^ 1].cap += pushed;
                    return pushed;
                }
            }
        }
        return 0;
    }

    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            it.assign(n, 0);
            while (long long f = dfs(s, t, LLONG_MAX)) flow += f;
        }
        return flow;
    }

    long long flowOn(int id) const { return e[id ^ 1].cap; }

    vector<bool> minCutSide(int s) const {
        vector<bool> seen(n, false);
        vector<int> stk{s};
        seen[s] = true;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (int id : g[u])
                if (e[id].cap > 0 && !seen[e[id].to]) {
                    seen[e[id].to] = true;
                    stk.push_back(e[id].to);
                }
        }
        return seen;
    }
};

int main() {
    // Classic CLRS network, max flow 23
    {
        Dinic g(6);
        int edges[][3] = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12},
                          {3, 2, 9},  {2, 4, 14}, {4, 3, 7},  {3, 5, 20}, {4, 5, 4}};
        vector<int> ids;
        for (auto& ed : edges) ids.push_back(g.addEdge(ed[0], ed[1], ed[2]));
        assert(g.maxFlow(0, 5) == 23);
        // flow conservation and capacity constraints
        vector<long long> balance(6, 0);
        for (int i = 0; i < 10; i++) {
            long long f = g.flowOn(ids[i]);
            assert(0 <= f && f <= edges[i][2]);
            balance[edges[i][0]] -= f;
            balance[edges[i][1]] += f;
        }
        assert(balance[0] == -23 && balance[5] == 23);
        for (int v = 1; v <= 4; v++) assert(balance[v] == 0);
        // the min cut has the same capacity
        vector<bool> side = g.minCutSide(0);
        long long cut = 0;
        for (auto& ed : edges)
            if (side[ed[0]] && !side[ed[1]]) cut += ed[2];
        assert(cut == 23 && side[0] && !side[5]);
    }
    // Bipartite matching: left {0,1,2}, right {0,1,2}; edges 0-0, 0-1, 1-0, 2-1 -> max matching 2
    {
        int L = 3, R = 3, s = L + R, t = s + 1;
        Dinic g(t + 1);
        for (int i = 0; i < L; i++) g.addEdge(s, i, 1);
        for (int j = 0; j < R; j++) g.addEdge(L + j, t, 1);
        int pairs[][2] = {{0, 0}, {0, 1}, {1, 0}, {2, 1}};
        for (auto& p : pairs) g.addEdge(p[0], L + p[1], 1);
        assert(g.maxFlow(s, t) == 2);
    }
    // Random graphs: max flow equals the brute-force minimum s-t cut (enumerate all subsets)
    mt19937 rng(8128);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 6 + 2, m = rng() % 15;
        int s = 0, t = n - 1;
        Dinic g(n);
        vector<array<long long, 3>> edges;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            long long c = rng() % 10;
            g.addEdge(u, v, c);
            edges.push_back({u, v, c});
        }
        long long flow = g.maxFlow(s, t);
        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!(mask >> s & 1) || (mask >> t & 1)) continue;  // s inside, t outside
            long long cut = 0;
            for (auto& ed : edges)
                if ((mask >> ed[0] & 1) && !(mask >> ed[1] & 1)) cut += ed[2];
            best = min(best, cut);
        }
        assert(flow == best);
    }
    cout << "max-flow-dinic: OK\n";
    return 0;
}
