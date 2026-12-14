/*
 * Problem : Shortest Palindrome (LeetCode 214)
 * Link    : https://leetcode.com/problems/shortest-palindrome/
 * Pattern : Strings (KMP prefix function)
 * Level   : Hard
 *
 * Task    : Prepend as few characters as possible to a string to make it a palindrome; return
 *           the resulting palindrome.
 * Idea    : Whatever we prepend must mirror the tail, so the answer keeps the longest prefix of s
 *           that is already a palindrome and prepends the reverse of the rest. A prefix P of s
 *           is a palindrome iff P equals a suffix of reverse(s). So build t = s + '#' + rev(s):
 *           the prefix function at the end of t is the longest prefix of s that is also a suffix
 *           of rev(s), i.e. the longest palindromic prefix. '#' stops the match from running
 *           past the middle. Checking every prefix directly would be O(n^2).
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Empty string; already a palindrome; forgetting the separator (then the "border" can
 *           be longer than s).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string shortestPalindrome(string s) {
        string rev(s.rbegin(), s.rend());
        string t = s + "#" + rev;
        int n = t.size();
        vector<int> pi(n, 0);
        for (int i = 1, k = 0; i < n; ++i) {
            while (k > 0 && t[i] != t[k]) k = pi[k - 1];
            if (t[i] == t[k]) ++k;
            pi[i] = k;
        }
        int keep = pi[n - 1];  // longest palindromic prefix of s
        return rev.substr(0, s.size() - keep) + s;
    }
};

int main() {
    Solution s;
    assert(s.shortestPalindrome("aacecaaa") == "aaacecaaa");
    assert(s.shortestPalindrome("abcd") == "dcbabcd");
    assert(s.shortestPalindrome("") == "");             // edge
    assert(s.shortestPalindrome("a") == "a");
    assert(s.shortestPalindrome("aba") == "aba");       // already a palindrome
    assert(s.shortestPalindrome("aab") == "baab");
    cout << "0214-shortest-palindrome: OK\n";
}
