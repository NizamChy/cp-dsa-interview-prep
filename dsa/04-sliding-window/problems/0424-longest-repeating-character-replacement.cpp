/*
 * Problem : Longest Repeating Character Replacement (LeetCode 424)
 * Link    : https://leetcode.com/problems/longest-repeating-character-replacement/
 * Pattern : Sliding Window (variable size with a counter)
 * Level   : Medium
 *
 * Task    : In an uppercase string you may change at most k characters; find the longest block of
 *           one repeated letter you can create.
 * Idea    : A window can be made uniform iff (window length - count of its most frequent letter) <= k.
 *           Grow the window to the right; when it breaks the rule, slide the left edge by one.
 *           Trick: maxFreq is never decreased. That is safe because the answer only improves when a
 *           window with a HIGHER maxFreq appears; while maxFreq is stale the window just slides at
 *           constant length (never shrinks below the best found), so no better answer is missed.
 * Time    : O(n)      Space : O(26)
 * Pitfalls: k = 0 (longest run of equal letters); k >= n (whole string); using `if` not `while` to
 *           shrink is intentional here because the window never needs to shrink by more than one.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        int freq[26] = {};
        int l = 0, maxFreq = 0, best = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            maxFreq = max(maxFreq, ++freq[s[r] - 'A']);
            if (r - l + 1 - maxFreq > k) {   // too many letters to change: slide the left edge
                freq[s[l] - 'A']--;
                l++;
            }
            best = max(best, r - l + 1);
        }
        return best;
    }
};

int main() {
    Solution s;
    assert(s.characterReplacement("ABAB", 2) == 4);
    assert(s.characterReplacement("AABABBA", 1) == 4);
    assert(s.characterReplacement("A", 0) == 1);           // edge: single char
    assert(s.characterReplacement("ABCDE", 0) == 1);       // k = 0
    assert(s.characterReplacement("AAAB", 5) == 4);        // k bigger than needed
    assert(s.characterReplacement("BAAAB", 1) == 4);
    cout << "0424-longest-repeating-character-replacement: OK\n";
}
