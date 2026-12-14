/*
 * Problem : Critical Connections in a Network (LeetCode 1192)
 * Link    : https://leetcode.com/problems/critical-connections-in-a-network/
 * Pattern : Advanced graphs (bridges, Tarjan's low-link)
 * Level   : Hard
 *
 * Task    : In a connected undirected network, list every connection whose removal would
 *           disconnect some pair of servers.
 * Idea    : Removing each edge and re-checking connectivity is O(E * (V + E)). Tarjan does it in
 *           one DFS. tin[u] = time u was first visited; low[u] = smallest tin reachable from u's
 *           DFS subtree using tree edges down plus at most ONE back edge. For a tree edge u -> v,
 *           if low[v] > tin[u], nothing in v's subtree can climb back to u or above without that
 *           edge, so it is the only link between the two parts: a bridge. If some back edge from
 *           v's subtree reaches u or an ancestor, the edge lies on a cycle and is not critical.
 * Time    : O(V + E)      Space : O(V + E)
 * Pitfalls: Skip the edge back to the parent by EDGE ID, not by parent vertex, so parallel edges
 *           are handled. Recursion depth can reach V (use an iterative DFS for 10^5+ in C++ if the
 *           stack is small). Output order is free.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<pair<int, int>>> adj;  // (neighbour, edge id)
    vector<int> tin, low;
    int timer = 0;
    vector<vector<int>> bridges;

    void dfs(int u, int parentEdge) {
        tin[u] = low[u] = timer++;
        for (auto [v, id] : adj[u]) {
            if (id == parentEdge) continue;
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);  // back edge
            } else {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.push_back({u, v});
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        adj.assign(n, {});
        for (int i = 0; i < (int)connections.size(); ++i) {
            adj[connections[i][0]].push_back({connections[i][1], i});
            adj[connections[i][1]].push_back({connections[i][0], i});
        }
        tin.assign(n, -1);
        low.assign(n, 0);
        timer = 0;
        bridges.clear();
        for (int v = 0; v < n; ++v)
            if (tin[v] == -1) dfs(v, -1);
        return bridges;
    }
};

vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& e : v) if (e[0] > e[1]) swap(e[0], e[1]);
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    { vector<vector<int>> c{{0, 1}, {1, 2}, {2, 0}, {1, 3}}; assert((norm(s.criticalConnections(4, c)) == vector<vector<int>>{{1, 3}})); }
    { vector<vector<int>> c{{0, 1}}; assert((norm(s.criticalConnections(2, c)) == vector<vector<int>>{{0, 1}})); }  // edge: n = 2
    { vector<vector<int>> c{{0, 1}, {1, 2}, {2, 0}}; assert((s.criticalConnections(3, c).empty())); }               // pure cycle
    { vector<vector<int>> c{{0, 1}, {1, 2}, {2, 3}}; assert((norm(s.criticalConnections(4, c)) == vector<vector<int>>{{0, 1}, {1, 2}, {2, 3}})); }
    {   // two triangles joined by one bridge 2-3
        vector<vector<int>> c{{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}};
        assert((norm(s.criticalConnections(6, c)) == vector<vector<int>>{{2, 3}}));
    }
    cout << "1192-critical-connections-in-a-network: OK\n";
}
