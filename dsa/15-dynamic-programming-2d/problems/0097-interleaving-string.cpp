/*
 * Problem : Interleaving String (LeetCode 97)
 * Link    : https://leetcode.com/problems/interleaving-string/
 * Pattern : Dynamic Programming (2D) / two-sequence DP
 * Level   : Medium
 *
 * Task    : Can s3 be formed by merging s1 and s2 while keeping the internal order of each?
 * Idea    : ok(i, j) = the first i chars of s1 and first j of s2 can form the first i+j of s3.
 *           ok(i, j) = (ok(i-1, j) && s1[i-1] == s3[i+j-1]) || (ok(i, j-1) && s2[j-1] == s3[i+j-1]).
 *           Plain recursion branches twice per char when both strings match (exponential). One row suffices.
 * Time    : O(n * m)      Space : O(m)
 * Pitfalls: Check |s1| + |s2| == |s3| first. Empty strings. Greedy "take from s1 when it matches" fails.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.size(), m = s2.size();
        if (n + m != (int)s3.size()) return false;
        vector<bool> ok(m + 1, false);  // ok[j] for the current i
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= m; ++j) {
                if (i == 0 && j == 0) { ok[j] = true; continue; }
                bool fromS1 = i > 0 && ok[j] && s1[i - 1] == s3[i + j - 1];      // ok[j] is still row i-1
                bool fromS2 = j > 0 && ok[j - 1] && s2[j - 1] == s3[i + j - 1];  // ok[j-1] is already row i
                ok[j] = fromS1 || fromS2;
            }
        return ok[m];
    }
};

int main() {
    Solution s;
    assert(s.isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    assert(!s.isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    assert(s.isInterleave("", "", ""));          // edge: all empty
    assert(!s.isInterleave("a", "", "b"));
    assert(!s.isInterleave("a", "b", "abc"));    // length mismatch
    assert(s.isInterleave("ab", "", "ab"));
    cout << "0097-interleaving-string: OK\n";
}
