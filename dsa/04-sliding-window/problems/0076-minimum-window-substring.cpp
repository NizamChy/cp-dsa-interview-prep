/*
 * Problem : Minimum Window Substring (LeetCode 76)
 * Link    : https://leetcode.com/problems/minimum-window-substring/
 * Pattern : Sliding Window (variable size, shrink while valid)
 * Level   : Hard
 *
 * Task    : Return the shortest contiguous piece of s that contains every character of t, counting
 *           repeats (t = "AA" needs two A's). Return "" if there is none.
 * Idea    : Checking all substrings is O(n^2 * alphabet). Expand r until the window covers t, then
 *           shrink l as far as it stays valid, recording the smallest; then expand again. `need[c]`
 *           holds how many more c's the window still owes (negative = surplus) and `missing` is the
 *           total still owed, so validity is a single check. Why it is correct: for each l the first r
 *           that makes the window valid is the best partner for that l, and both pointers only move
 *           forward, so every candidate (l, best r) is seen once.
 * Time    : O(|s| + |t|)      Space : O(alphabet)
 * Pitfalls: Duplicate characters in t; case sensitivity; t longer than s; return "" not the whole
 *           string when there is no answer; store start + length, not substrings, inside the loop.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) need[c]++;
        int missing = t.size();
        int bestStart = 0, bestLen = INT_MAX;
        for (int l = 0, r = 0; r < (int)s.size(); r++) {
            if (need[s[r]]-- > 0) missing--;       // s[r] was still owed
            while (missing == 0) {                 // window [l, r] covers t: try to shrink
                if (r - l + 1 < bestLen) {
                    bestLen = r - l + 1;
                    bestStart = l;
                }
                if (++need[s[l]] > 0) missing++;   // dropping s[l] makes us owe it again
                l++;
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
    }
};

int main() {
    Solution s;
    assert(s.minWindow("ADOBECODEBANC", "ABC") == "BANC");
    assert(s.minWindow("a", "a") == "a");
    assert(s.minWindow("a", "aa") == "");                 // edge: not enough copies
    assert(s.minWindow("ab", "b") == "b");
    assert(s.minWindow("aaflslflsldkalskaaa", "aaa") == "aaa");
    assert(s.minWindow("abc", "C") == "");                // case-sensitive
    cout << "0076-minimum-window-substring: OK\n";
}
