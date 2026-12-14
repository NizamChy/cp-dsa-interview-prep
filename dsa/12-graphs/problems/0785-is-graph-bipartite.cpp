/*
 * Problem : Is Graph Bipartite? (LeetCode 785)
 * Link    : https://leetcode.com/problems/is-graph-bipartite/
 * Pattern : Graphs (BFS 2-colouring)
 * Level   : Medium
 *
 * Task    : Decide whether the nodes of an undirected graph (given as adjacency lists, possibly
 *           disconnected) can be split into two groups with every edge going between the groups.
 * Idea    : Try to colour nodes with two colours so every edge joins different colours. In a
 *           connected component the colour of the start node forces every other node's colour
 *           (neighbours must take the opposite colour), so BFS either colours the component
 *           consistently or finds an edge whose ends got the same colour. That conflict means an
 *           odd cycle, and a graph is bipartite exactly when it has no odd cycle. Repeat from
 *           every uncoloured node to cover all components.
 * Time    : O(V + E)      Space : O(V)
 * Pitfalls: The graph may be disconnected: start BFS from every uncoloured node. Isolated nodes
 *           are fine.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = (int)graph.size();
        vector<int> color(n, -1);
        for (int s = 0; s < n; ++s) {
            if (color[s] != -1) continue;
            color[s] = 0;
            queue<int> q;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : graph[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return false;  // odd cycle
                    }
                }
            }
        }
        return true;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}; assert(s.isBipartite(g) == false); }  // triangle 0-1-2
    { vector<vector<int>> g{{1, 3}, {0, 2}, {1, 3}, {0, 2}}; assert(s.isBipartite(g) == true); }          // 4-cycle
    { vector<vector<int>> g{{}, {2}, {1}}; assert(s.isBipartite(g) == true); }                             // edge: isolated node
    { vector<vector<int>> g{{1}, {0}, {3}, {2}}; assert(s.isBipartite(g) == true); }
    { vector<vector<int>> g{{}, {2, 3}, {1, 3}, {1, 2}}; assert(s.isBipartite(g) == false); }            // odd cycle in 2nd component
    cout << "0785-is-graph-bipartite: OK\n";
}
