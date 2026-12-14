/*
 * Problem : Longest Palindromic Substring (LeetCode 5)
 * Link    : https://leetcode.com/problems/longest-palindromic-substring/
 * Pattern : Dynamic Programming (1D) / expand around center
 * Level   : Medium
 *
 * Task    : Return any longest contiguous piece of the string that reads the same both ways.
 * Idea    : Every palindrome has a center: a character (odd length) or a gap between two (even length).
 *           For each of the 2n-1 centers, expand while the ends match. Brute force checks all O(n^2)
 *           substrings in O(n) each = O(n^3). The interval DP pal[i][j] = s[i]==s[j] && pal[i+1][j-1]
 *           is also O(n^2) time but O(n^2) memory; expansion gets O(1) memory. Manacher is O(n).
 * Time    : O(n^2)    Space : O(1)
 * Pitfalls: Forgetting even-length centers ("cbbd" -> "bb"). Off-by-one when converting the expanded
 *           (l, r) back to a substring: after the loop the palindrome is s[l+1 .. r-1].
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size(), bestL = 0, bestLen = 0;
        auto expand = [&](int l, int r) {
            while (l >= 0 && r < n && s[l] == s[r]) { --l; ++r; }
            int len = r - l - 1;  // palindrome is s[l+1 .. r-1]
            if (len > bestLen) { bestLen = len; bestL = l + 1; }
        };
        for (int i = 0; i < n; ++i) {
            expand(i, i);      // odd length
            expand(i, i + 1);  // even length
        }
        return s.substr(bestL, bestLen);
    }
};

int main() {
    Solution s;
    { string r = s.longestPalindrome("babad"); assert(r == "bab" || r == "aba"); }
    assert(s.longestPalindrome("cbbd") == "bb");                       // even center
    assert(s.longestPalindrome("a") == "a");                           // edge: single char
    assert(s.longestPalindrome("forgeeksskeegfor") == "geeksskeeg");
    assert(s.longestPalindrome("abcd").size() == 1);                   // no palindrome longer than 1
    cout << "0005-longest-palindromic-substring: OK\n";
}
