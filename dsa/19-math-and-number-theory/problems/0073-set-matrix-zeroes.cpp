/*
 * Problem : Set Matrix Zeroes (LeetCode 73)
 * Link    : https://leetcode.com/problems/set-matrix-zeroes/
 * Pattern : Matrix / in-place markers
 * Level   : Medium
 *
 * Task    : Wherever the grid has a 0, wipe that cell's whole row and column to 0, in place.
 * Idea    : Zeroing while scanning spreads fake zeros, so first record which rows/columns to
 *           clear. Two boolean arrays cost O(m + n); to get O(1) reuse row 0 and column 0 as
 *           those arrays. They are themselves data, so remember separately (two flags) whether
 *           row 0 / column 0 originally contained a zero, and clear them last - otherwise the
 *           markers would wipe them before they are read.
 * Time    : O(m*n)      Space : O(1)
 * Pitfalls: Processing row 0 / column 0 before the inner cells; the shared corner cell [0][0].
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void setZeroes(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        bool row0 = false, col0 = false;
        for (int j = 0; j < n; ++j) if (g[0][j] == 0) row0 = true;
        for (int i = 0; i < m; ++i) if (g[i][0] == 0) col0 = true;
        for (int i = 1; i < m; ++i)
            for (int j = 1; j < n; ++j)
                if (g[i][j] == 0) { g[i][0] = 0; g[0][j] = 0; }
        for (int i = 1; i < m; ++i)
            for (int j = 1; j < n; ++j)
                if (g[i][0] == 0 || g[0][j] == 0) g[i][j] = 0;
        if (row0) for (int j = 0; j < n; ++j) g[0][j] = 0;
        if (col0) for (int i = 0; i < m; ++i) g[i][0] = 0;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
      s.setZeroes(g); assert((g == vector<vector<int>>{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}})); }
    { vector<vector<int>> g{{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
      s.setZeroes(g); assert((g == vector<vector<int>>{{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}})); }
    { vector<vector<int>> g{{1}}; s.setZeroes(g); assert((g == vector<vector<int>>{{1}})); }   // edge
    { vector<vector<int>> g{{1, 0}}; s.setZeroes(g); assert((g == vector<vector<int>>{{0, 0}})); }
    { vector<vector<int>> g{{1, 2}, {0, 3}}; s.setZeroes(g); assert((g == vector<vector<int>>{{0, 2}, {0, 0}})); }
    cout << "0073-set-matrix-zeroes: OK\n";
}
