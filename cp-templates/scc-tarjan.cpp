/*
 * Template : Strongly connected components (Tarjan) + condensation DAG
 *
 * Usage    : TarjanSCC s(n);  s.addEdge(u, v);  int c = s.run();
 *            s.comp[v]  -> id of v's component in [0, c)
 *            Component ids come out in REVERSE topological order of the condensation:
 *            for every edge u -> v with comp[u] != comp[v] we have comp[u] > comp[v].
 *            s.condensation() -> adjacency list of the DAG of components (deduplicated).
 * When     : 2-SAT, "minimum edges to make the graph strongly connected", cycles in directed graphs,
 *            reducing a directed graph to a DAG before DP.
 * Complexity: O(n + m) time and memory.
 * Pitfalls : Recursive; for n around 1e6 on a path graph increase the stack or write it iteratively.
 */
#include <bits/stdc++.h>
using namespace std;

struct TarjanSCC {
    int n, timer = 0, comps = 0;
    vector<vector<int>> g;
    vector<int> tin, low, comp, stk;
    vector<bool> onStack;

    explicit TarjanSCC(int n_) : n(n_), g(n_) {}
    void addEdge(int u, int v) { g[u].push_back(v); }

    void dfs(int u) {
        tin[u] = low[u] = timer++;
        stk.push_back(u);
        onStack[u] = true;
        for (int v : g[u]) {
            if (tin[v] == -1) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {  // u is the root of an SCC
            while (true) {
                int v = stk.back();
                stk.pop_back();
                onStack[v] = false;
                comp[v] = comps;
                if (v == u) break;
            }
            comps++;
        }
    }

    int run() {
        tin.assign(n, -1);
        low.assign(n, 0);
        comp.assign(n, -1);
        onStack.assign(n, false);
        for (int i = 0; i < n; i++)
            if (tin[i] == -1) dfs(i);
        return comps;
    }

    vector<vector<int>> condensation() const {
        vector<vector<int>> dag(comps);
        for (int u = 0; u < n; u++)
            for (int v : g[u])
                if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
        for (auto& lst : dag) {
            sort(lst.begin(), lst.end());
            lst.erase(unique(lst.begin(), lst.end()), lst.end());
        }
        return dag;
    }
};

int main() {
    // Hand test: {0,1,2} -> {3,4,5}, and {6} alone
    {
        TarjanSCC s(7);
        int edges[][2] = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 5}, {5, 3}};
        for (auto& e : edges) s.addEdge(e[0], e[1]);
        assert(s.run() == 3);
        assert(s.comp[0] == s.comp[1] && s.comp[1] == s.comp[2]);
        assert(s.comp[3] == s.comp[4] && s.comp[4] == s.comp[5]);
        assert(s.comp[0] != s.comp[3] && s.comp[6] != s.comp[0] && s.comp[6] != s.comp[3]);
        assert(s.comp[0] > s.comp[3]);  // reverse topological numbering
        auto dag = s.condensation();
        assert((dag[s.comp[0]] == vector<int>{s.comp[3]}));
        assert(dag[s.comp[3]].empty());
    }
    // Random test against transitive closure
    mt19937 rng(1234);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 10 + 1, m = rng() % 25;
        TarjanSCC s(n);
        vector<vector<bool>> reach(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) reach[i][i] = true;
        for (int e = 0; e < m; e++) {
            int u = rng() % n, v = rng() % n;
            s.addEdge(u, v);
            reach[u][v] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (reach[i][k] && reach[k][j]) reach[i][j] = true;
        int c = s.run();
        set<int> ids;
        for (int u = 0; u < n; u++) {
            ids.insert(s.comp[u]);
            for (int v = 0; v < n; v++) assert((s.comp[u] == s.comp[v]) == (reach[u][v] && reach[v][u]));
            for (int v : s.g[u])
                if (s.comp[u] != s.comp[v]) assert(s.comp[u] > s.comp[v]);
        }
        assert((int)ids.size() == c && *ids.begin() == 0 && *ids.rbegin() == c - 1);
    }
    cout << "scc-tarjan: OK\n";
    return 0;
}
