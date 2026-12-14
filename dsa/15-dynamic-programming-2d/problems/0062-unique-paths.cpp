/*
 * Problem : Unique Paths (LeetCode 62)
 * Link    : https://leetcode.com/problems/unique-paths/
 * Pattern : Dynamic Programming (2D) / grid DP
 * Level   : Medium
 *
 * Task    : A robot on an m x n grid starts top-left and moves only right or down. Count paths to bottom-right.
 * Idea    : paths(r, c) = paths(r-1, c) + paths(r, c-1), first row and column are 1. Rolling a single row
 *           works because cell c only needs "above" (old row[c]) and "left" (new row[c-1]).
 *           Closed form: C(m+n-2, m-1), computed incrementally to avoid overflow.
 * Time    : O(m * n)      Space : O(n)
 * Pitfalls: Factorials overflow fast; if using the formula, multiply then divide step by step in 64-bit.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> row(n, 1);
        for (int r = 1; r < m; ++r)
            for (int c = 1; c < n; ++c)
                row[c] += row[c - 1];  // above + left
        return row[n - 1];
    }

    int uniquePathsCombinatorics(int m, int n) {
        long long res = 1;
        // C(m+n-2, k) with k = m-1; after step i, res = C(n-1+i, i), always an integer
        for (int i = 1; i <= m - 1; ++i) res = res * (n - 1 + i) / i;
        return (int)res;
    }
};

int main() {
    Solution s;
    assert(s.uniquePaths(3, 7) == 28);
    assert(s.uniquePaths(3, 2) == 3);
    assert(s.uniquePaths(1, 1) == 1);  // edge: already at the target
    assert(s.uniquePaths(10, 10) == 48620);
    assert(s.uniquePathsCombinatorics(3, 7) == 28);
    assert(s.uniquePathsCombinatorics(10, 10) == 48620);
    assert(s.uniquePathsCombinatorics(1, 5) == 1);
    cout << "0062-unique-paths: OK\n";
}
