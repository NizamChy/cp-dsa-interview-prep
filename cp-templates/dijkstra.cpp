/*
 * Template : Dijkstra single-source shortest paths (non-negative weights) with path reconstruction
 *
 * Usage    : vector<vector<pair<int, long long>>> adj(n);   adj[u].push_back({v, w});
 *            auto [dist, par] = dijkstra(adj, src);       // dist[v] == INF if unreachable
 *            vector<int> path = buildPath(par, src, v);   // empty if unreachable
 * When     : Shortest path with weights >= 0 (network delay, cheapest route, grid with costs).
 *            Weights only 0/1 -> 0-1 BFS with deque. All weights equal -> plain BFS.
 *            Negative weights -> Bellman-Ford (or SPFA); all pairs with n <= 400 -> Floyd-Warshall.
 * Complexity: O((n + m) log n) time, O(n + m) memory.
 * Pitfalls : Skip stale heap entries (d > dist[u]); use long long distances; never with negative edges.
 */
#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX / 4;

pair<vector<long long>, vector<int>> dijkstra(const vector<vector<pair<int, long long>>>& adj, int src) {
    int n = (int)adj.size();
    vector<long long> dist(n, INF);
    vector<int> par(n, -1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;  // stale entry
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                par[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, par};
}

vector<int> buildPath(const vector<int>& par, int src, int target) {
    vector<int> path;
    for (int v = target; v != -1; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}

int main() {
    // Hand test (directed)
    {
        int n = 6;
        vector<vector<pair<int, long long>>> adj(n);
        auto addEdge = [&](int u, int v, long long w) { adj[u].push_back({v, w}); };
        addEdge(0, 1, 4);
        addEdge(0, 2, 1);
        addEdge(2, 1, 2);
        addEdge(1, 3, 1);
        addEdge(2, 3, 5);
        addEdge(3, 4, 3);
        auto [dist, par] = dijkstra(adj, 0);
        assert((dist == vector<long long>{0, 3, 1, 4, 7, INF}));
        assert((buildPath(par, 0, 4) == vector<int>{0, 2, 1, 3, 4}));
        assert((buildPath(par, 0, 0) == vector<int>{0}));
        assert(buildPath(par, 0, 5).empty());
    }
    // Random test against Floyd-Warshall
    mt19937 rng(31337);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 8 + 1, m = rng() % 25;
        vector<vector<pair<int, long long>>> adj(n);
        vector<vector<long long>> fw(n, vector<long long>(n, INF));
        for (int i = 0; i < n; i++) fw[i][i] = 0;
        for (int e = 0; e < m; e++) {
            int u = rng() % n, v = rng() % n;
            long long w = rng() % 20;
            adj[u].push_back({v, w});
            fw[u][v] = min(fw[u][v], w);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (fw[i][k] < INF && fw[k][j] < INF) fw[i][j] = min(fw[i][j], fw[i][k] + fw[k][j]);
        int src = rng() % n;
        auto [dist, par] = dijkstra(adj, src);
        for (int v = 0; v < n; v++) {
            assert(dist[v] == fw[src][v]);
            if (dist[v] < INF) {
                vector<int> p = buildPath(par, src, v);
                assert(!p.empty() && p.front() == src && p.back() == v);
                long long len = 0;  // the path's real length must equal dist[v]
                for (int i = 0; i + 1 < (int)p.size(); i++) {
                    long long best = INF;
                    for (auto [to, w] : adj[p[i]])
                        if (to == p[i + 1]) best = min(best, w);
                    len += best;
                }
                assert(len == dist[v]);
            }
        }
    }
    cout << "dijkstra: OK\n";
    return 0;
}
