/*
 * Problem : Palindromic Substrings (LeetCode 647)
 * Link    : https://leetcode.com/problems/palindromic-substrings/
 * Pattern : Dynamic Programming (1D) / expand around center
 * Level   : Medium
 *
 * Task    : Count how many substrings (by position, so repeats count separately) are palindromes.
 * Idea    : Same center expansion as LC 5, but every successful expansion step is one more palindrome,
 *           so add 1 each time the ends still match. 2n-1 centers, each expands at most n/2 times.
 *           DP alternative: pal[i][j] filled by increasing length, count the true cells (O(n^2) memory).
 * Time    : O(n^2)    Space : O(1)
 * Pitfalls: Count both odd and even centers. Answer can reach n(n+1)/2 (all same letter); fine for n <= 1000.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countSubstrings(string s) {
        int n = s.size(), total = 0;
        for (int c = 0; c < 2 * n - 1; ++c) {
            int l = c / 2, r = l + c % 2;  // c even -> odd-length center, c odd -> gap
            while (l >= 0 && r < n && s[l] == s[r]) { ++total; --l; ++r; }
        }
        return total;
    }
};

int main() {
    Solution s;
    assert(s.countSubstrings("abc") == 3);
    assert(s.countSubstrings("aaa") == 6);
    assert(s.countSubstrings("a") == 1);     // edge: single char
    assert(s.countSubstrings("abba") == 6);  // a, b, b, a, bb, abba
    cout << "0647-palindromic-substrings: OK\n";
}
