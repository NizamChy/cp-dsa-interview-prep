/*
 * Problem : Permutation in String (LeetCode 567)
 * Link    : https://leetcode.com/problems/permutation-in-string/
 * Pattern : Sliding Window (fixed size with a match counter)
 * Level   : Medium
 *
 * Task    : Decide whether some rearrangement of s1 appears as a contiguous block inside s2
 *           (lowercase letters).
 * Idea    : A block is a rearrangement of s1 iff it has the same letter counts. Generating all
 *           permutations is factorial. Slide a window of length |s1| across s2, adding the entering
 *           letter and removing the leaving one. Instead of comparing 26 counts each step, track
 *           `matches` = how many of the 26 letters currently have equal counts; only the two letters
 *           that changed can flip, so each step is O(1). matches == 26 means we found one.
 * Time    : O(|s1| + |s2|)      Space : O(26)
 * Pitfalls: |s1| > |s2| (false immediately); update matches on both the add and the remove side;
 *           the very first full window must be checked too.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int m = s1.size(), n = s2.size();
        if (m > n) return false;
        array<int, 26> need{}, have{};
        for (char c : s1) need[c - 'a']++;
        int matches = 0;
        for (int i = 0; i < 26; i++) matches += need[i] == have[i];

        auto change = [&](int letter, int delta) {
            if (have[letter] == need[letter]) matches--;   // was equal, will not be after the change
            have[letter] += delta;
            if (have[letter] == need[letter]) matches++;   // became equal
        };

        for (int r = 0; r < n; r++) {
            change(s2[r] - 'a', +1);
            if (r >= m) change(s2[r - m] - 'a', -1);       // keep the window length at m
            if (matches == 26) return true;
        }
        return false;
    }
};

int main() {
    Solution s;
    assert(s.checkInclusion("ab", "eidbaooo"));
    assert(!s.checkInclusion("ab", "eidboaoo"));
    assert(!s.checkInclusion("abc", "ab"));              // edge: pattern longer than text
    assert(s.checkInclusion("a", "a"));
    assert(s.checkInclusion("adc", "dcda"));             // match at the very end
    assert(!s.checkInclusion("aab", "abbb"));            // counts must match, not just letters
    assert(s.checkInclusion("aab", "abab"));             // "aba" is a rearrangement of "aab"
    cout << "0567-permutation-in-string: OK\n";
}
