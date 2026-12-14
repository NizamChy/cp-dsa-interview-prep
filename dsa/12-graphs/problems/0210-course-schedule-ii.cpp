/*
 * Problem : Course Schedule II (LeetCode 210)
 * Link    : https://leetcode.com/problems/course-schedule-ii/
 * Pattern : Graphs (topological sort, DFS with three colours)
 * Level   : Medium
 *
 * Task    : Return any order in which all courses can be taken given "b before a" rules, or an
 *           empty list if no order exists.
 * Idea    : DFS version of topological sort (Kahn's version is in 0207). Colour nodes WHITE
 *           (unvisited), GRAY (on the current DFS path), BLACK (finished). Meeting a GRAY node
 *           means we followed an edge back into the current path: a cycle. When a node finishes,
 *           all nodes reachable from it have already finished, so appending nodes at finish time
 *           and reversing the list puts every node before everything it points to, which is a
 *           valid topological order.
 * Time    : O(V + E)      Space : O(V + E)
 * Pitfalls: GRAY vs BLACK: reaching a BLACK node is fine (already placed), only GRAY means a
 *           cycle. Remember to reverse the finish order. Deep chains can need O(V) recursion.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    enum { WHITE, GRAY, BLACK };
    vector<vector<int>> adj;
    vector<int> color, order;

    bool dfs(int u) {  // false if a cycle is found
        color[u] = GRAY;
        for (int v : adj[u]) {
            if (color[v] == GRAY) return false;
            if (color[v] == WHITE && !dfs(v)) return false;
        }
        color[u] = BLACK;
        order.push_back(u);
        return true;
    }

public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        adj.assign(numCourses, {});
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);  // prerequisite -> course
        color.assign(numCourses, WHITE);
        order.clear();
        for (int v = 0; v < numCourses; ++v)
            if (color[v] == WHITE && !dfs(v)) return {};
        reverse(order.begin(), order.end());
        return order;
    }
};

// A valid answer contains every course once and respects every rule.
bool validOrder(int n, const vector<vector<int>>& pre, const vector<int>& order) {
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;
        pos[order[i]] = i;
    }
    for (auto& p : pre)
        if (pos[p[1]] > pos[p[0]]) return false;
    return true;
}

int main() {
    Solution s;
    { vector<vector<int>> p{{1, 0}}; assert((s.findOrder(2, p) == vector<int>{0, 1})); }
    { vector<vector<int>> p{{1, 0}, {2, 0}, {3, 1}, {3, 2}}; assert(validOrder(4, p, s.findOrder(4, p))); }
    { vector<vector<int>> p; assert((s.findOrder(1, p) == vector<int>{0})); }        // edge: one course
    { vector<vector<int>> p{{1, 0}, {0, 1}}; assert((s.findOrder(2, p).empty())); }  // cycle
    { vector<vector<int>> p{{2, 1}, {1, 0}, {0, 2}, {3, 0}}; assert((s.findOrder(4, p).empty())); }
    { vector<vector<int>> p{{3, 2}, {2, 1}, {1, 0}, {5, 4}}; assert(validOrder(6, p, s.findOrder(6, p))); }
    cout << "0210-course-schedule-ii: OK\n";
}
