/*
 * Problem : Swim in Rising Water (LeetCode 778)
 * Link    : https://leetcode.com/problems/swim-in-rising-water/
 * Pattern : Advanced graphs (minimax path with Dijkstra)
 * Level   : Hard
 *
 * Task    : On an n x n grid of distinct elevations, at time t you may swim between adjacent cells
 *           whose elevations are both <= t. Find the earliest t at which you can get from the
 *           top-left to the bottom-right cell.
 * Idea    : The time needed for a path is the MAXIMUM elevation on it, and we want the path that
 *           minimises that maximum. Dijkstra still works with "cost = max(cost so far, next cell)"
 *           instead of a sum, because this cost also never decreases along a path, which is the
 *           only property Dijkstra's greedy settling relies on. Pop the cell with the lowest
 *           current bottleneck; the first time the target is popped, that bottleneck is optimal.
 *           Alternatives: binary search on t with a BFS check (O(n^2 log n^2)), or add cells in
 *           increasing elevation to a Union-Find until start and end connect.
 * Time    : O(n^2 log n)      Space : O(n^2)
 * Pitfalls: The start cell's own elevation counts (answer >= grid[0][0]). 1x1 grid -> grid[0][0].
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        vector<vector<bool>> done(n, vector<bool>(n, false));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;  // (time, r, c)
        pq.push({grid[0][0], 0, 0});
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [t, r, c] = pq.top();
            pq.pop();
            if (done[r][c]) continue;
            done[r][c] = true;
            if (r == n - 1 && c == n - 1) return t;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n || done[nr][nc]) continue;
                pq.push({max(t, grid[nr][nc]), nr, nc});
            }
        }
        return -1;  // unreachable for valid input
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{0, 2}, {1, 3}}; assert(s.swimInWater(g) == 3); }
    {
        vector<vector<int>> g{{0, 1, 2, 3, 4}, {24, 23, 22, 21, 5}, {12, 13, 14, 15, 16}, {11, 17, 18, 19, 20}, {10, 9, 8, 7, 6}};
        assert(s.swimInWater(g) == 16);  // spiral around the high middle
    }
    { vector<vector<int>> g{{0}}; assert(s.swimInWater(g) == 0); }        // edge: 1x1
    { vector<vector<int>> g{{3, 2}, {0, 1}}; assert(s.swimInWater(g) == 3); }  // start is the bottleneck
    cout << "0778-swim-in-rising-water: OK\n";
}
