/*
 * Problem : Spiral Matrix (LeetCode 54)
 * Link    : https://leetcode.com/problems/spiral-matrix/
 * Pattern : Matrix simulation (shrinking boundaries)
 * Level   : Medium
 *
 * Task    : List all cells of an m x n grid in clockwise spiral order starting at the top-left.
 * Idea    : Keep four walls top/bottom/left/right. Walk the top row, move the top wall down;
 *           walk the right column, move the right wall left; then the bottom row and left
 *           column, but only if those walls have not crossed. Each cell lies on exactly one
 *           ring and every wall move removes the row/column just printed, so nothing is
 *           visited twice. (A "visited" grid + direction vector also works but uses O(mn).)
 * Time    : O(m*n)      Space : O(1) besides the output
 * Pitfalls: Single row or single column (without the two re-checks the middle part is printed
 *           twice); non-square matrices.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> res;
        if (matrix.empty() || matrix[0].empty()) return res;
        int top = 0, bot = (int)matrix.size() - 1, left = 0, right = (int)matrix[0].size() - 1;
        while (top <= bot && left <= right) {
            for (int j = left; j <= right; ++j) res.push_back(matrix[top][j]);
            ++top;
            for (int i = top; i <= bot; ++i) res.push_back(matrix[i][right]);
            --right;
            if (top <= bot) {
                for (int j = right; j >= left; --j) res.push_back(matrix[bot][j]);
                --bot;
            }
            if (left <= right) {
                for (int i = bot; i >= top; --i) res.push_back(matrix[i][left]);
                ++left;
            }
        }
        return res;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> m{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
      assert((s.spiralOrder(m) == vector<int>{1, 2, 3, 6, 9, 8, 7, 4, 5})); }
    { vector<vector<int>> m{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
      assert((s.spiralOrder(m) == vector<int>{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7})); }
    { vector<vector<int>> m{{1}, {2}, {3}}; assert((s.spiralOrder(m) == vector<int>{1, 2, 3})); }  // one column
    { vector<vector<int>> m{{1, 2, 3}}; assert((s.spiralOrder(m) == vector<int>{1, 2, 3})); }      // one row
    { vector<vector<int>> m{{7}}; assert((s.spiralOrder(m) == vector<int>{7})); }
    cout << "0054-spiral-matrix: OK\n";
}
