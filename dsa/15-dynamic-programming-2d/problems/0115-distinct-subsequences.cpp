/*
 * Problem : Distinct Subsequences (LeetCode 115)
 * Link    : https://leetcode.com/problems/distinct-subsequences/
 * Pattern : Dynamic Programming (2D) / two-sequence DP
 * Level   : Hard
 *
 * Task    : Count the ways to delete characters from s so that what remains equals t (different index sets count separately).
 * Idea    : W(i, j) = ways the first i chars of s produce the first j chars of t.
 *           W(i, j) = W(i-1, j) (don't use s[i-1]) + [s[i-1] == t[j-1]] * W(i-1, j-1) (match it).
 *           W(i, 0) = 1 (empty t), W(0, j>0) = 0. 1D: iterate j DOWNWARD so W(i-1, j-1) is still the old value.
 * Time    : O(|s| * |t|)      Space : O(|t|)
 * Pitfalls: The answer fits in 32 bits but intermediate cells can overflow; accumulate in unsigned 64-bit
 *           (wrap-around is well defined, and the final value is exact because it fits).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numDistinct(string s, string t) {
        int m = t.size();
        vector<unsigned long long> ways(m + 1, 0);
        ways[0] = 1;
        for (char ch : s)
            for (int j = m; j >= 1; --j)  // downward: ways[j-1] is still the previous row
                if (t[j - 1] == ch) ways[j] += ways[j - 1];
        return (int)ways[m];
    }
};

int main() {
    Solution s;
    assert(s.numDistinct("rabbbit", "rabbit") == 3);
    assert(s.numDistinct("babgbag", "bag") == 5);
    assert(s.numDistinct("a", "b") == 0);      // edge: impossible
    assert(s.numDistinct("a", "a") == 1);
    assert(s.numDistinct("ab", "abc") == 0);   // t longer than s
    assert(s.numDistinct("aaa", "a") == 3);
    cout << "0115-distinct-subsequences: OK\n";
}
