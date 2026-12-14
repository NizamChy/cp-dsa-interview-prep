/*
 * Problem : Regular Expression Matching (LeetCode 10)
 * Link    : https://leetcode.com/problems/regular-expression-matching/
 * Pattern : Dynamic Programming (2D) / two-sequence DP
 * Level   : Hard
 *
 * Task    : Full-string match of s against a pattern where '.' is any one char and 'x*' is zero or more x.
 * Idea    : M(i, j) = s[i..] matches p[j..] (suffix form). Let first = i < |s| && (p[j] == s[i] || p[j] == '.').
 *           If p[j+1] == '*':  M(i, j) = M(i, j+2)            (use x* zero times)
 *                                     || first && M(i+1, j)   (consume one char, keep x*)
 *           else:              M(i, j) = first && M(i+1, j+1).
 *           Base: M(|s|, |p|) = true. Plain backtracking is exponential on "aaaa..." vs "a*a*a*...b".
 * Time    : O(|s| * |p|)      Space : O(|s| * |p|)
 * Pitfalls: Empty s can still match "a*b*". '*' binds to the previous char only. i can equal |s|
 *           while the pattern still has x* pairs left, so run i up to |s| inclusive.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        vector<vector<bool>> M(n + 1, vector<bool>(m + 1, false));
        M[n][m] = true;
        for (int i = n; i >= 0; --i)
            for (int j = m - 1; j >= 0; --j) {
                bool first = i < n && (p[j] == s[i] || p[j] == '.');
                if (j + 1 < m && p[j + 1] == '*')
                    M[i][j] = M[i][j + 2] || (first && M[i + 1][j]);
                else
                    M[i][j] = first && M[i + 1][j + 1];
            }
        return M[0][0];
    }
};

int main() {
    Solution s;
    assert(!s.isMatch("aa", "a"));
    assert(s.isMatch("aa", "a*"));
    assert(s.isMatch("ab", ".*"));
    assert(s.isMatch("aab", "c*a*b"));
    assert(!s.isMatch("mississippi", "mis*is*p*."));
    assert(s.isMatch("", "a*b*"));            // edge: empty string, all-star pattern
    assert(!s.isMatch("", "a"));
    assert(!s.isMatch("aaaaaaaaaaaaaaaaaaab", "a*a*a*a*a*a*a*a*a*c"));  // backtracking killer
    cout << "0010-regular-expression-matching: OK\n";
}
