/*
 * Problem : Shortest Path Visiting All Nodes (LeetCode 847)
 * Link    : https://leetcode.com/problems/shortest-path-visiting-all-nodes/
 * Pattern : Dynamic Programming (2D) / bitmask DP via BFS
 * Level   : Hard
 *
 * Task    : In a connected undirected graph with n <= 12 nodes, find the fewest edge moves of a walk that
 *           touches every node. You may start and end anywhere and repeat nodes/edges.
 * Idea    : State = (current node, set of visited nodes as a bitmask): n * 2^n states. All edges cost 1,
 *           so multi-source BFS from every (v, {v}) gives the shortest distance to each state; the first
 *           time any state with the full mask is popped, that distance is the answer.
 *           This is the unweighted cousin of the Held-Karp TSP DP dp[mask][v].
 * Time    : O(2^n * n^2) (states x edges)      Space : O(2^n * n)
 * Pitfalls: A visited array on the node alone is wrong: revisiting a node with a bigger mask is progress.
 *           n == 1 -> 0. Start from ALL nodes at once rather than running n separate BFSs.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = graph.size(), full = (1 << n) - 1;
        if (n == 1) return 0;
        vector<vector<int>> dist(n, vector<int>(1 << n, -1));
        queue<pair<int, int>> q;  // (node, mask)
        for (int v = 0; v < n; ++v) {
            dist[v][1 << v] = 0;
            q.push({v, 1 << v});
        }
        while (!q.empty()) {
            auto [v, mask] = q.front();
            q.pop();
            for (int u : graph[v]) {
                int nm = mask | (1 << u);
                if (dist[u][nm] != -1) continue;
                dist[u][nm] = dist[v][mask] + 1;
                if (nm == full) return dist[u][nm];
                q.push({u, nm});
            }
        }
        return -1;  // unreachable for a connected graph
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{1, 2, 3}, {0}, {0}, {0}}; assert(s.shortestPathLength(g) == 4); }  // star: 1-0-2-0-3
    { vector<vector<int>> g{{1}, {0, 2, 4}, {1, 3, 4}, {2}, {1, 2}}; assert(s.shortestPathLength(g) == 4); }
    { vector<vector<int>> g{{}}; assert(s.shortestPathLength(g) == 0); }                         // edge: one node
    { vector<vector<int>> g{{1}, {0, 2}, {1, 3}, {2}}; assert(s.shortestPathLength(g) == 3); }  // simple path
    cout << "0847-shortest-path-visiting-all-nodes: OK\n";
}
