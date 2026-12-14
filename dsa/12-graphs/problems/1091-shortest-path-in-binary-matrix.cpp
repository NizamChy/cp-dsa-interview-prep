/*
 * Problem : Shortest Path in Binary Matrix (LeetCode 1091)
 * Link    : https://leetcode.com/problems/shortest-path-in-binary-matrix/
 * Pattern : Graphs (grid BFS, 8 directions)
 * Level   : Medium
 *
 * Task    : In an n x n 0/1 grid, find the number of cells on the shortest path of 0-cells from
 *           the top-left to the bottom-right corner, moving in any of 8 directions; -1 if none.
 * Idea    : Every move costs 1, so BFS from the start cell visits cells in order of path length;
 *           the first time the target is dequeued, its distance is the shortest possible. Store
 *           the distance in the grid itself (or a separate array) and mark cells when they are
 *           pushed so each cell enters the queue once. DFS would find *a* path, not the shortest.
 * Time    : O(n^2)      Space : O(n^2)
 * Pitfalls: Start or end blocked -> -1. A 1x1 grid [[0]] has answer 1 (cells, not moves).
 *           Eight directions, not four.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        if (n == 0 || grid[0][0] != 0 || grid[n - 1][n - 1] != 0) return -1;
        vector<vector<int>> dist(n, vector<int>(n, 0));  // 0 = unvisited
        queue<pair<int, int>> q;
        q.push({0, 0});
        dist[0][0] = 1;
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            if (r == n - 1 && c == n - 1) return dist[r][c];
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = r + dr, nc = c + dc;
                    if ((dr == 0 && dc == 0) || nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                    if (grid[nr][nc] != 0 || dist[nr][nc] != 0) continue;
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
        }
        return -1;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{0, 1}, {1, 0}}; assert(s.shortestPathBinaryMatrix(g) == 2); }   // diagonal step
    { vector<vector<int>> g{{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}; assert(s.shortestPathBinaryMatrix(g) == 4); }
    { vector<vector<int>> g{{1, 0, 0}, {1, 1, 0}, {1, 1, 0}}; assert(s.shortestPathBinaryMatrix(g) == -1); }  // start blocked
    { vector<vector<int>> g{{0}}; assert(s.shortestPathBinaryMatrix(g) == 1); }               // edge: 1x1
    { vector<vector<int>> g{{0, 0}, {0, 1}}; assert(s.shortestPathBinaryMatrix(g) == -1); }   // end blocked
    { vector<vector<int>> g{{0, 1, 1}, {1, 0, 1}, {1, 1, 0}}; assert(s.shortestPathBinaryMatrix(g) == 3); }
    cout << "1091-shortest-path-in-binary-matrix: OK\n";
}
