/*
 * Problem : Course Schedule (LeetCode 207)
 * Link    : https://leetcode.com/problems/course-schedule/
 * Pattern : Graphs (topological sort, Kahn's algorithm / cycle detection)
 * Level   : Medium
 *
 * Task    : Courses have "take b before a" rules. Decide whether all courses can be finished.
 * Idea    : Courses are nodes, each rule [a, b] is a directed edge b -> a. Everything can be
 *           finished iff the graph has no directed cycle. Kahn's algorithm: repeatedly take a
 *           course with in-degree 0 (no unmet prerequisites) and "remove" it, lowering its
 *           neighbours' in-degrees. Why it works: a DAG always has some node with in-degree 0,
 *           and removing it leaves a DAG, so the process removes every node. Nodes on a cycle
 *           always keep in-degree >= 1, so if fewer than n nodes get removed there is a cycle.
 * Time    : O(V + E)      Space : O(V + E)
 * Pitfalls: Edge direction (prerequisite -> course). Self-loops [a, a] are cycles. Courses with
 *           no edges still count toward n.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& p : prerequisites) {
            adj[p[1]].push_back(p[0]);
            indeg[p[0]]++;
        }
        queue<int> q;
        for (int v = 0; v < numCourses; ++v)
            if (indeg[v] == 0) q.push(v);
        int taken = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++taken;
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return taken == numCourses;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> p{{1, 0}}; assert(s.canFinish(2, p) == true); }
    { vector<vector<int>> p{{1, 0}, {0, 1}}; assert(s.canFinish(2, p) == false); }
    { vector<vector<int>> p; assert(s.canFinish(1, p) == true); }                 // edge: no rules
    { vector<vector<int>> p{{0, 1}, {1, 2}, {2, 0}}; assert(s.canFinish(3, p) == false); }
    { vector<vector<int>> p{{0, 0}}; assert(s.canFinish(1, p) == false); }        // self-loop
    { vector<vector<int>> p{{1, 0}, {2, 0}, {3, 1}, {3, 2}}; assert(s.canFinish(4, p) == true); }  // diamond
    cout << "0207-course-schedule: OK\n";
}
