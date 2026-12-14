/*
 * Problem : Path With Minimum Effort (LeetCode 1631)
 * Link    : https://leetcode.com/problems/path-with-minimum-effort/
 * Pattern : Advanced graphs (minimax Dijkstra on a grid)
 * Level   : Medium
 *
 * Task    : Walk from the top-left to the bottom-right of a height grid (4 directions). A route's
 *           effort is its largest absolute height difference between consecutive cells; find the
 *           smallest possible effort.
 * Idea    : Edge weight = |h[a] - h[b]|, path cost = max edge weight on the path. Like LC 778,
 *           max() is monotone (extending a path never lowers its cost), so Dijkstra's greedy
 *           choice stays valid: the cell popped with the smallest effort can never be improved
 *           later. Relax with max(effort[u], w) instead of effort[u] + w.
 *           Alternatives: binary search on the answer + BFS feasibility check, or Kruskal-style
 *           Union-Find adding edges by increasing weight until the corners connect.
 * Time    : O(R * C * log(R * C))      Space : O(R * C)
 * Pitfalls: Single cell -> 0. Use the stale-entry check (e > effort[r][c]).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int R = (int)heights.size(), C = (int)heights[0].size();
        vector<vector<int>> effort(R, vector<int>(C, INT_MAX));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
        effort[0][0] = 0;
        pq.push({0, 0, 0});
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [e, r, c] = pq.top();
            pq.pop();
            if (e > effort[r][c]) continue;
            if (r == R - 1 && c == C - 1) return e;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int ne = max(e, abs(heights[nr][nc] - heights[r][c]));
                if (ne < effort[nr][nc]) {
                    effort[nr][nc] = ne;
                    pq.push({ne, nr, nc});
                }
            }
        }
        return 0;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> h{{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}; assert(s.minimumEffortPath(h) == 2); }
    { vector<vector<int>> h{{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}; assert(s.minimumEffortPath(h) == 1); }
    {
        vector<vector<int>> h{{1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1}};
        assert(s.minimumEffortPath(h) == 0);  // a flat snake path exists
    }
    { vector<vector<int>> h{{5}}; assert(s.minimumEffortPath(h) == 0); }  // edge: single cell
    { vector<vector<int>> h{{1, 10}}; assert(s.minimumEffortPath(h) == 9); }
    cout << "1631-path-with-minimum-effort: OK\n";
}
