/*
 * Problem : Find the Index of the First Occurrence in a String (LeetCode 28)
 * Link    : https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
 * Pattern : Strings (KMP)
 * Level   : Easy
 *
 * Task    : Return the first position where the needle string appears inside the haystack, or -1.
 * Idea    : Comparing the needle at every start is O(n*m) in the worst case ("aaaa...ab").
 *           KMP precomputes pi[i] = length of the longest proper prefix of needle[0..i] that is
 *           also a suffix of it. On a mismatch after matching k characters we already know the
 *           last k text characters equal needle[0..k-1], so the longest shorter prefix that can
 *           still match is pi[k-1] - fall back to it instead of restarting. The text pointer never
 *           moves backward, and k only grows by 1 per character, so the total work is linear.
 * Time    : O(n + m)      Space : O(m)
 * Pitfalls: Empty needle returns 0; needle longer than haystack; overlapping self-similar
 *           patterns like "aab" in "aaab".
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int strStr(string haystack, string needle) {
        int m = needle.size();
        if (m == 0) return 0;
        vector<int> pi(m, 0);
        for (int i = 1, k = 0; i < m; ++i) {
            while (k > 0 && needle[i] != needle[k]) k = pi[k - 1];
            if (needle[i] == needle[k]) ++k;
            pi[i] = k;
        }
        for (int i = 0, k = 0; i < (int)haystack.size(); ++i) {
            while (k > 0 && haystack[i] != needle[k]) k = pi[k - 1];
            if (haystack[i] == needle[k]) ++k;
            if (k == m) return i - m + 1;
        }
        return -1;
    }
};

int main() {
    Solution s;
    assert(s.strStr("sadbutsad", "sad") == 0);
    assert(s.strStr("leetcode", "leeto") == -1);
    assert(s.strStr("aaaaab", "aab") == 3);           // fallback inside a run of a's
    assert(s.strStr("mississippi", "issip") == 4);
    assert(s.strStr("a", "a") == 0);                  // edge: equal strings
    assert(s.strStr("abc", "abcd") == -1);            // edge: needle longer
    assert(s.strStr("abc", "") == 0);                 // edge: empty needle
    cout << "0028-find-the-index-of-the-first-occurrence-in-a-string: OK\n";
}
