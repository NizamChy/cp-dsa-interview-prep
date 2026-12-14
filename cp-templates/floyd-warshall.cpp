/*
 * Template : Floyd-Warshall all-pairs shortest paths with path reconstruction and negative-cycle check
 *
 * Usage    : FloydWarshall fw(n);  fw.addEdge(u, v, w);  (directed; call twice for undirected)
 *            fw.run();
 *            fw.d[u][v]          // INF if unreachable
 *            fw.getPath(u, v)    // vertex list, empty if unreachable
 *            fw.hasNegativeCycle()  // true if some d[i][i] < 0 (then distances through it are meaningless)
 * When     : n <= ~400-500, all-pairs queries, transitive closure (use bool and |=),
 *            "find the city with the smallest number of neighbours within a threshold" (LeetCode 1334).
 * Complexity: O(n^3) time, O(n^2) memory.
 * Pitfalls : Loop order is k (middle vertex) OUTERMOST. Guard INF + x. Initialize d[i][i] = 0.
 */
#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX / 4;

struct FloydWarshall {
    int n;
    vector<vector<long long>> d;
    vector<vector<int>> nxt;  // nxt[u][v] = vertex after u on a shortest u -> v path

    explicit FloydWarshall(int n_) : n(n_), d(n_, vector<long long>(n_, INF)), nxt(n_, vector<int>(n_, -1)) {
        for (int i = 0; i < n; i++) d[i][i] = 0, nxt[i][i] = i;
    }
    void addEdge(int u, int v, long long w) {
        if (w < d[u][v]) d[u][v] = w, nxt[u][v] = v;
    }
    void run() {
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] >= INF) continue;
                for (int j = 0; j < n; j++)
                    if (d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = d[i][k] + d[k][j];
                        nxt[i][j] = nxt[i][k];
                    }
            }
    }
    bool hasNegativeCycle() const {
        for (int i = 0; i < n; i++)
            if (d[i][i] < 0) return true;
        return false;
    }
    vector<int> getPath(int u, int v) const {
        if (nxt[u][v] == -1) return {};
        vector<int> path{u};
        while (u != v) {
            u = nxt[u][v];
            path.push_back(u);
        }
        return path;
    }
};

int main() {
    // Hand test with a negative edge but no negative cycle (cycle 0->1->2->3->0 has weight 4)
    {
        FloydWarshall fw(4);
        fw.addEdge(0, 1, 3);
        fw.addEdge(1, 2, -2);
        fw.addEdge(0, 2, 4);
        fw.addEdge(2, 3, 2);
        fw.addEdge(3, 0, 1);
        fw.run();
        assert(!fw.hasNegativeCycle());
        assert(fw.d[0][2] == 1);
        assert(fw.d[0][3] == 3);
        assert(fw.d[3][2] == 2);
        assert(fw.d[1][0] == 1);
        assert((fw.getPath(0, 3) == vector<int>{0, 1, 2, 3}));
        assert((fw.getPath(3, 2) == vector<int>{3, 0, 1, 2}));
        assert((fw.getPath(2, 2) == vector<int>{2}));
    }
    // Negative cycle: 0->1->2->3->0 = 3 - 2 + 2 - 4 = -1
    {
        FloydWarshall fw(4);
        fw.addEdge(0, 1, 3);
        fw.addEdge(1, 2, -2);
        fw.addEdge(2, 3, 2);
        fw.addEdge(3, 0, -4);
        fw.run();
        assert(fw.hasNegativeCycle());
    }
    // Unreachable pair
    {
        FloydWarshall fw(3);
        fw.addEdge(0, 1, 5);
        fw.run();
        assert(fw.d[1][0] == INF && fw.getPath(1, 0).empty());
        assert(fw.d[0][1] == 5 && fw.d[0][2] == INF);
    }
    // Random non-negative graphs against "relax every edge n times from each source"
    mt19937 rng(555);
    for (int iter = 0; iter < 200; iter++) {
        int n = rng() % 9 + 1, m = rng() % 30;
        FloydWarshall fw(n);
        vector<array<long long, 3>> edges;
        for (int e = 0; e < m; e++) {
            int u = rng() % n, v = rng() % n;
            long long w = rng() % 15;
            fw.addEdge(u, v, w);
            edges.push_back({u, v, w});
        }
        fw.run();
        for (int s = 0; s < n; s++) {
            vector<long long> dist(n, INF);
            dist[s] = 0;
            for (int rd = 0; rd < n; rd++)
                for (auto& e : edges)
                    if (dist[e[0]] < INF) dist[e[1]] = min(dist[e[1]], dist[e[0]] + e[2]);
            for (int v = 0; v < n; v++) {
                assert(fw.d[s][v] == dist[v]);
                vector<int> p = fw.getPath(s, v);
                assert(p.empty() == (dist[v] == INF));
            }
        }
    }
    cout << "floyd-warshall: OK\n";
    return 0;
}
