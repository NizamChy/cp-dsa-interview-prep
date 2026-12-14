/*
 * Problem : Longest Increasing Path in a Matrix (LeetCode 329)
 * Link    : https://leetcode.com/problems/longest-increasing-path-in-a-matrix/
 * Pattern : Dynamic Programming (2D) / memoised DFS on a DAG
 * Level   : Hard
 *
 * Task    : Moving up/down/left/right, find the longest path whose values strictly increase.
 * Idea    : Edges go from smaller to strictly larger value, so the grid is a DAG (no cycles) and
 *           longest(cell) = 1 + max longest(neighbour with larger value) can be memoised. Each cell is
 *           solved once and looks at 4 neighbours. No visited set is needed: strictness forbids cycles.
 *           Alternative without recursion: Kahn's topological sort, peeling layers by out-degree.
 * Time    : O(m * n)      Space : O(m * n)
 * Pitfalls: Recursion depth can reach m*n (200*200 = 40000 frames) - fine in C++, mention it.
 *           Non-strict increase would create cycles and break the DAG argument.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m = 0, n = 0;
    vector<vector<int>> memo;

    int dfs(const vector<vector<int>>& g, int r, int c) {
        if (memo[r][c]) return memo[r][c];
        static const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int best = 1;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && g[nr][nc] > g[r][c])
                best = max(best, 1 + dfs(g, nr, nc));
        }
        return memo[r][c] = best;
    }

public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        m = matrix.size();
        n = matrix[0].size();
        memo.assign(m, vector<int>(n, 0));
        int ans = 0;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) ans = max(ans, dfs(matrix, r, c));
        return ans;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{9, 9, 4}, {6, 6, 8}, {2, 1, 1}}; assert(s.longestIncreasingPath(g) == 4); }  // 1,2,6,9
    { vector<vector<int>> g{{3, 4, 5}, {3, 2, 6}, {2, 2, 1}}; assert(s.longestIncreasingPath(g) == 4); }  // 3,4,5,6
    { vector<vector<int>> g{{1}}; assert(s.longestIncreasingPath(g) == 1); }                              // edge: 1x1
    { vector<vector<int>> g{{7, 7}, {7, 7}}; assert(s.longestIncreasingPath(g) == 1); }                   // all equal
    { vector<vector<int>> g{{1, 2, 3}, {6, 5, 4}, {7, 8, 9}}; assert(s.longestIncreasingPath(g) == 9); }  // snake
    cout << "0329-longest-increasing-path-in-a-matrix: OK\n";
}
