/*
 * Problem : Range Sum Query 2D - Immutable (LeetCode 304)
 * Link    : https://leetcode.com/problems/range-sum-query-2d-immutable/
 * Pattern : 2D prefix sums (inclusion-exclusion)
 * Level   : Medium
 *
 * Task    : Preprocess a fixed matrix so the sum inside any axis-aligned sub-rectangle can be
 *           answered in constant time.
 * Idea    : P[i][j] = sum of the top-left i x j block. Built by inclusion-exclusion:
 *           P[i][j] = a[i-1][j-1] + P[i-1][j] + P[i][j-1] - P[i-1][j-1] (the overlap was added twice).
 *           A query rectangle is the big block minus the strip above minus the strip to the left,
 *           plus the top-left corner that was subtracted twice.
 * Time    : O(m*n) build, O(1) per query      Space : O(m*n)
 * Pitfalls: The +1 shift on both axes; adding back the corner; empty matrix.
 */
#include <bits/stdc++.h>
using namespace std;

class NumMatrix {
    vector<vector<long long>> P;
public:
    NumMatrix(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = m ? matrix[0].size() : 0;
        P.assign(m + 1, vector<long long>(n + 1, 0));
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                P[i][j] = matrix[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1];
    }
    int sumRegion(int row1, int col1, int row2, int col2) {
        return static_cast<int>(P[row2 + 1][col2 + 1] - P[row1][col2 + 1] - P[row2 + 1][col1] + P[row1][col1]);
    }
};

int main() {
    vector<vector<int>> mat{{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
    NumMatrix nm(mat);
    assert(nm.sumRegion(2, 1, 4, 3) == 8);
    assert(nm.sumRegion(1, 1, 2, 2) == 11);
    assert(nm.sumRegion(1, 2, 2, 4) == 12);
    assert(nm.sumRegion(0, 0, 0, 0) == 3);      // edge: single cell
    assert(nm.sumRegion(0, 0, 4, 4) == 58);     // whole matrix
    for (int r1 = 0; r1 < 5; ++r1)              // brute-force cross-check of every rectangle
        for (int c1 = 0; c1 < 5; ++c1)
            for (int r2 = r1; r2 < 5; ++r2)
                for (int c2 = c1; c2 < 5; ++c2) {
                    int brute = 0;
                    for (int i = r1; i <= r2; ++i)
                        for (int j = c1; j <= c2; ++j) brute += mat[i][j];
                    assert(nm.sumRegion(r1, c1, r2, c2) == brute);
                }
    cout << "0304-range-sum-query-2d-immutable: OK\n";
}
