/*
 * Problem : Repeated Substring Pattern (LeetCode 459)
 * Link    : https://leetcode.com/problems/repeated-substring-pattern/
 * Pattern : Strings (prefix function / period)
 * Level   : Easy
 *
 * Task    : Decide whether the string is some shorter block repeated two or more times.
 * Idea    : Trying every block length that divides n is O(n * d(n)), fine but not elegant.
 *           With the prefix function, L = pi[n-1] is the longest border, and p = n - L is the
 *           smallest period of s (s[i] == s[i + p] for all valid i). s is a whole number of
 *           copies of its first p characters exactly when p divides n and p < n (L > 0).
 *           (The one-liner: s is repeated iff s occurs in (s + s) with first and last char removed.)
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Single character (false); "abac" has border 1 but period 3 does not divide 4.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int n = s.size();
        vector<int> pi(n, 0);
        for (int i = 1, k = 0; i < n; ++i) {
            while (k > 0 && s[i] != s[k]) k = pi[k - 1];
            if (s[i] == s[k]) ++k;
            pi[i] = k;
        }
        int border = pi[n - 1];
        int period = n - border;
        return border > 0 && n % period == 0;
    }
};

int main() {
    Solution s;
    assert(s.repeatedSubstringPattern("abab"));
    assert(!s.repeatedSubstringPattern("aba"));
    assert(s.repeatedSubstringPattern("abcabcabcabc"));
    assert(!s.repeatedSubstringPattern("a"));         // edge: one char
    assert(s.repeatedSubstringPattern("aa"));
    assert(!s.repeatedSubstringPattern("abac"));      // border 1, period 3 does not divide 4
    assert(s.repeatedSubstringPattern("abaababaab")); // "abaab" twice
    cout << "0459-repeated-substring-pattern: OK\n";
}
