/*
 * Problem : Rotate Image (LeetCode 48)
 * Link    : https://leetcode.com/problems/rotate-image/
 * Pattern : Arrays (matrix manipulation in place)
 * Level   : Medium
 *
 * Task    : Turn an n x n matrix a quarter turn clockwise, modifying it in place.
 * Idea    : Copying into a new matrix is easy but uses O(n^2) extra memory. A clockwise turn equals a
 *           transpose (swap across the main diagonal) followed by reversing every row. Both steps are
 *           in place. Why: a clockwise turn sends cell (i, j) to (j, n-1-i). The transpose sends (i, j)
 *           to (j, i), and reversing each row sends (j, i) to (j, n-1-i): the same place.
 *           (Counter-clockwise: transpose, then reverse every column, or reverse rows first.)
 * Time    : O(n^2)      Space : O(1)
 * Pitfalls: Transposing the whole matrix instead of only j > i swaps everything back; n = 1;
 *           mixing up clockwise and counter-clockwise.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) std::swap(matrix[i][j], matrix[j][i]);
        for (auto& row : matrix) reverse(row.begin(), row.end());
    }
};

int main() {
    Solution s;
    {
        vector<vector<int>> m{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        s.rotate(m);
        assert((m == vector<vector<int>>{{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));
    }
    {
        vector<vector<int>> m{{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
        s.rotate(m);
        assert((m == vector<vector<int>>{{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}}));
    }
    {
        vector<vector<int>> m{{42}};  // edge: 1x1
        s.rotate(m);
        assert((m == vector<vector<int>>{{42}}));
    }
    {
        vector<vector<int>> m{{1, 2}, {3, 4}};
        for (int t = 0; t < 4; t++) s.rotate(m);  // four quarter turns = identity
        assert((m == vector<vector<int>>{{1, 2}, {3, 4}}));
    }
    cout << "0048-rotate-image: OK\n";
}
