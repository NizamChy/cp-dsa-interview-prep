/*
 * Problem : Minimum Path Sum (LeetCode 64)
 * Link    : https://leetcode.com/problems/minimum-path-sum/
 * Pattern : Dynamic Programming (2D) / grid DP
 * Level   : Medium
 *
 * Task    : In a grid of non-negative costs, go from top-left to bottom-right moving right/down only;
 *           minimise the sum of visited cells.
 * Idea    : best(r, c) = grid[r][c] + min(best(r-1, c), best(r, c-1)). Moves only go right/down, so the
 *           graph is a DAG and row-major order is a valid topological order. One rolling row suffices.
 *           (If moves could go in all 4 directions it would be Dijkstra, not this DP.)
 * Time    : O(m * n)      Space : O(n)
 * Pitfalls: First row / first column have only one predecessor. Single-cell grid.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> best(n);
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                if (r == 0 && c == 0) best[c] = grid[0][0];
                else if (r == 0) best[c] = best[c - 1] + grid[r][c];
                else if (c == 0) best[c] = best[c] + grid[r][c];
                else best[c] = min(best[c], best[c - 1]) + grid[r][c];
            }
        return best[n - 1];
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}; assert(s.minPathSum(g) == 7); }
    { vector<vector<int>> g{{1, 2, 3}, {4, 5, 6}}; assert(s.minPathSum(g) == 12); }
    { vector<vector<int>> g{{5}}; assert(s.minPathSum(g) == 5); }          // edge: 1x1
    { vector<vector<int>> g{{1}, {2}, {3}}; assert(s.minPathSum(g) == 6); }  // single column
    cout << "0064-minimum-path-sum: OK\n";
}
