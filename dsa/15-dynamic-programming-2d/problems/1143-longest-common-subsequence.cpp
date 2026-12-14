/*
 * Problem : Longest Common Subsequence (LeetCode 1143)
 * Link    : https://leetcode.com/problems/longest-common-subsequence/
 * Pattern : Dynamic Programming (2D) / two-sequence DP
 * Level   : Medium
 *
 * Task    : Length of the longest sequence of characters appearing in order (not necessarily adjacent) in both strings.
 * Idea    : L(i, j) for prefixes a[0..i), b[0..j): if a[i-1] == b[j-1] then L(i-1, j-1) + 1,
 *           else max(L(i-1, j), L(i, j-1)). Brute force enumerates 2^n subsequences of one string.
 *           Space drops to O(min(n, m)) with two rows (we keep the full table version in the README).
 * Time    : O(n * m)      Space : O(m)
 * Pitfalls: Off-by-one: use prefix lengths so row/column 0 mean "empty prefix" = 0.
 *           With a single rolling row, save the diagonal before overwriting.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size(), m = text2.size();
        vector<int> above(m + 1, 0), cur(m + 1, 0);
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j)
                cur[j] = text1[i - 1] == text2[j - 1] ? above[j - 1] + 1 : max(above[j], cur[j - 1]);
            swap(above, cur);
        }
        return above[m];
    }
};

int main() {
    Solution s;
    assert(s.longestCommonSubsequence("abcde", "ace") == 3);
    assert(s.longestCommonSubsequence("abc", "abc") == 3);
    assert(s.longestCommonSubsequence("abc", "def") == 0);   // edge: nothing in common
    assert(s.longestCommonSubsequence("a", "a") == 1);
    assert(s.longestCommonSubsequence("bsbininm", "jmjkbkjkv") == 1);
    assert(s.longestCommonSubsequence("AGGTAB", "GXTXAYB") == 4);  // GTAB
    cout << "1143-longest-common-subsequence: OK\n";
}
