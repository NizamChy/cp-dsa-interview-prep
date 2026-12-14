/*
 * Template : Bellman-Ford shortest paths with negative edges and negative-cycle detection
 *
 * Usage    : vector<Edge> edges{{u, v, w}, ...};
 *            vector<long long> d = bellmanFord(n, edges, src);
 *              d[v] == INF   -> v unreachable from src
 *              d[v] == -INF  -> v reachable through a negative cycle (no shortest path exists)
 *              otherwise     -> exact shortest distance
 *            hasNegativeCycle(n, edges) -> any negative cycle anywhere in the graph
 * When     : Negative weights, "at most k edges" shortest path (run exactly k rounds on a copy of d,
 *            e.g. LeetCode 787 Cheapest Flights), detecting arbitrage / negative cycles,
 *            difference constraints (x_v - x_u <= w  ->  edge u->v with weight w).
 * Complexity: O(n * m) time, O(n) memory.
 */
#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX / 4;

struct Edge {
    int u, v;
    long long w;
};

vector<long long> bellmanFord(int n, const vector<Edge>& edges, int src) {
    vector<long long> d(n, INF);
    d[src] = 0;
    for (int rd = 0; rd < n - 1; rd++) {
        bool changed = false;
        for (const Edge& e : edges)
            if (d[e.u] < INF && d[e.u] + e.w < d[e.v]) {
                d[e.v] = d[e.u] + e.w;
                changed = true;
            }
        if (!changed) break;
    }
    // Anything that can still be relaxed is on / reachable from a negative cycle: spread -INF.
    for (int rd = 0; rd < n; rd++)
        for (const Edge& e : edges)
            if (d[e.u] < INF && d[e.v] != -INF && (d[e.u] == -INF || d[e.u] + e.w < d[e.v])) d[e.v] = -INF;
    return d;
}

bool hasNegativeCycle(int n, const vector<Edge>& edges) {
    vector<long long> d(n, 0);  // virtual source connected to every vertex with weight 0
    for (int rd = 0; rd < n; rd++) {
        bool changed = false;
        for (const Edge& e : edges)
            if (d[e.u] + e.w < d[e.v]) {
                d[e.v] = d[e.u] + e.w;
                changed = true;
            }
        if (!changed) return false;
    }
    return true;  // still relaxing after n rounds
}

int main() {
    // No negative cycle
    {
        vector<Edge> edges{{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 2}};
        auto d = bellmanFord(4, edges, 0);
        assert((d == vector<long long>{0, 4, 1, 3}));
        assert(!hasNegativeCycle(4, edges));
    }
    // Negative cycle 1 <-> 2 (total -2), reachable part becomes -INF
    {
        vector<Edge> edges{{0, 1, 1}, {1, 2, -1}, {2, 1, -1}, {2, 3, 2}, {0, 4, 5}, {4, 5, -2}};
        auto d = bellmanFord(7, edges, 0);
        assert(d[0] == 0);
        assert(d[1] == -INF && d[2] == -INF && d[3] == -INF);
        assert(d[4] == 5 && d[5] == 3);
        assert(d[6] == INF);
        assert(hasNegativeCycle(7, edges));
    }
    // Negative cycle not reachable from the source
    {
        vector<Edge> edges{{0, 1, 2}, {2, 3, -5}, {3, 2, 1}};
        auto d = bellmanFord(4, edges, 0);
        assert(d[1] == 2 && d[2] == INF && d[3] == INF);
        assert(hasNegativeCycle(4, edges));
    }
    // Random DAGs (edges go from smaller to larger index, so no cycles) against a DP in index order
    mt19937 rng(4242);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 8 + 1, m = rng() % 20;
        vector<Edge> edges;
        for (int e = 0; e < m && n >= 2; e++) {
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            if (u > v) swap(u, v);
            edges.push_back({u, v, (long long)(rng() % 21) - 10});
        }
        vector<long long> dp(n, INF);
        dp[0] = 0;
        for (int v = 0; v < n; v++)
            for (const Edge& e : edges)
                if (e.v == v && dp[e.u] < INF) dp[v] = min(dp[v], dp[e.u] + e.w);
        assert(bellmanFord(n, edges, 0) == dp);
        assert(!hasNegativeCycle(n, edges));
    }
    cout << "bellman-ford: OK\n";
    return 0;
}
