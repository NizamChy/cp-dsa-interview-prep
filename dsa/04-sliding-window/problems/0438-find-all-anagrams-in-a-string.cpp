/*
 * Problem : Find All Anagrams in a String (LeetCode 438)
 * Link    : https://leetcode.com/problems/find-all-anagrams-in-a-string/
 * Pattern : Sliding Window (fixed size)
 * Level   : Medium
 *
 * Task    : List every starting index in s where the next |p| characters are a rearrangement of p
 *           (lowercase letters).
 * Idea    : Recounting every window is O(n * |p|). Slide a window of exactly |p| characters, adding
 *           the entering letter and removing the leaving one, and compare the two 26-entry count
 *           arrays (O(26) per step, effectively constant). Why it works: two strings are anagrams iff
 *           their letter counts are equal, and the sliding update keeps the window's counts exact.
 *           The `matches` counter from LC 567 removes even the 26-factor.
 * Time    : O(26 * n) = O(n)      Space : O(26)
 * Pitfalls: |p| > |s| (empty answer); report the window's START index (r - m + 1); overlapping
 *           matches must all be reported ("abab", "ab" -> 0, 1, 2).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int n = s.size(), m = p.size();
        vector<int> result;
        if (m > n) return result;
        array<int, 26> need{}, window{};
        for (char c : p) need[c - 'a']++;
        for (int r = 0; r < n; r++) {
            window[s[r] - 'a']++;
            if (r >= m) window[s[r - m] - 'a']--;
            if (r >= m - 1 && window == need) result.push_back(r - m + 1);
        }
        return result;
    }
};

int main() {
    Solution s;
    assert((s.findAnagrams("cbaebabacd", "abc") == vector<int>{0, 6}));
    assert((s.findAnagrams("abab", "ab") == vector<int>{0, 1, 2}));   // overlapping
    assert((s.findAnagrams("a", "ab").empty()));                       // edge: pattern longer
    assert((s.findAnagrams("aaaa", "aa") == vector<int>{0, 1, 2}));
    assert((s.findAnagrams("xyz", "q").empty()));
    cout << "0438-find-all-anagrams-in-a-string: OK\n";
}
