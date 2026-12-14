/*
 * Problem : Course Schedule IV (LeetCode 1462)
 * Link    : https://leetcode.com/problems/course-schedule-iv/
 * Pattern : Advanced graphs (transitive closure: topological order + bitsets)
 * Level   : Medium
 *
 * Task    : Given direct prerequisite pairs [a, b] (a before b) in an acyclic graph, answer queries
 *           "is u a direct or indirect prerequisite of v?".
 * Idea    : Precompute, for every course, the full set of its ancestors (transitive closure), then
 *           each query is an O(1) bit lookup. Process courses in topological order (Kahn): when an
 *           edge u -> v is used, ancestors(v) |= ancestors(u) | {u}. This is correct because a
 *           course is popped only after ALL its direct prerequisites were popped, so their
 *           ancestor sets are already complete when they are merged into it. Storing the sets as
 *           bitset<100> makes each merge n/64 machine words.
 *           Alternative: Floyd-Warshall on booleans, reach[i][j] |= reach[i][k] && reach[k][j],
 *           O(n^3) = 10^6 for n = 100, also fine.
 * Time    : O(n + P * n/64 + Q)      Space : O(n^2 / 64)
 * Pitfalls: Direction: [a, b] means a is required for b. A course is not its own prerequisite.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        int n = numCourses;
        vector<vector<int>> adj(n);
        vector<int> indeg(n, 0);
        for (auto& p : prerequisites) {
            adj[p[0]].push_back(p[1]);
            indeg[p[1]]++;
        }
        vector<bitset<100>> anc(n);  // anc[v][u] = 1 if u is a prerequisite of v
        queue<int> q;
        for (int v = 0; v < n; ++v)
            if (indeg[v] == 0) q.push(v);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                anc[v] |= anc[u];
                anc[v][u] = 1;
                if (--indeg[v] == 0) q.push(v);
            }
        }
        vector<bool> res;
        res.reserve(queries.size());
        for (auto& qu : queries) res.push_back(anc[qu[1]][qu[0]]);
        return res;
    }
};

int main() {
    Solution s;
    {
        vector<vector<int>> p{{1, 0}}, q{{0, 1}, {1, 0}};
        assert((s.checkIfPrerequisite(2, p, q) == vector<bool>{false, true}));
    }
    {
        vector<vector<int>> p, q{{1, 0}, {0, 1}};  // edge: no prerequisites at all
        assert((s.checkIfPrerequisite(2, p, q) == vector<bool>{false, false}));
    }
    {
        vector<vector<int>> p{{1, 2}, {1, 0}, {2, 0}}, q{{1, 0}, {1, 2}};
        assert((s.checkIfPrerequisite(3, p, q) == vector<bool>{true, true}));
    }
    {
        vector<vector<int>> p{{0, 1}, {1, 2}, {2, 3}}, q{{0, 3}, {3, 0}, {1, 3}, {2, 2}};
        assert((s.checkIfPrerequisite(4, p, q) == vector<bool>{true, false, true, false}));  // transitive
    }
    cout << "1462-course-schedule-iv: OK\n";
}
