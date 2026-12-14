/*
 * Problem : Search a 2D Matrix (LeetCode 74)
 * Link    : https://leetcode.com/problems/search-a-2d-matrix/
 * Pattern : Binary Search (flattened index)
 * Level   : Medium
 *
 * Task    : Each row is sorted and each row starts above the previous row's last value. Decide whether
 *           a target is in the matrix in O(log(m*n)).
 * Idea    : Those two rules mean that reading the rows one after another gives a single sorted list of
 *           m*n values. So binary search over virtual indices 0..m*n-1 and map index i to
 *           (i / n, i % n). Scanning (O(mn)) or binary searching each row (O(m log n)) is slower.
 * Time    : O(log(m * n))      Space : O(1)
 * Pitfalls: Mapping uses the number of COLUMNS (n) for both / and %; m*n can overflow int for huge
 *           matrices; a 1x1 matrix. (LC 240 has weaker ordering and needs the staircase walk instead.)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int lo = 0, hi = m * n;  // first virtual index with value >= target, in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (matrix[mid / n][mid % n] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo < m * n && matrix[lo / n][lo % n] == target;
    }
};

int main() {
    Solution s;
    vector<vector<int>> mat{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    assert(s.searchMatrix(mat, 3));
    assert(!s.searchMatrix(mat, 13));
    assert(s.searchMatrix(mat, 60));                    // very last cell
    assert(!s.searchMatrix(mat, 61));                   // past the end
    assert(!s.searchMatrix(mat, 0));                    // before the start
    { vector<vector<int>> one{{1}}; assert(s.searchMatrix(one, 1) && !s.searchMatrix(one, 2)); }  // edge
    { vector<vector<int>> col{{1}, {3}}; assert(s.searchMatrix(col, 3)); }                        // one column
    cout << "0074-search-a-2d-matrix: OK\n";
}
