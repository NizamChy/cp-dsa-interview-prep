/*
 * Problem : Longest Substring Without Repeating Characters (LeetCode 3)
 * Link    : https://leetcode.com/problems/longest-substring-without-repeating-characters/
 * Pattern : Sliding Window (variable size, "jump" the left edge)
 * Level   : Medium
 *
 * Task    : Find the length of the longest contiguous piece of a string in which no character
 *           appears twice.
 * Idea    : Checking every substring is O(n^2) or worse. Grow the window to the right one character
 *           at a time. If the new character c already occurs inside the window at position p, no
 *           valid window ending here can include p, so move the left edge straight to p + 1.
 *           Remember the last index of every character to do that jump in O(1). Why it is correct:
 *           for each right end r, the window [l, r] is the longest duplicate-free one ending at r,
 *           and the answer ends at some r.
 * Time    : O(n)      Space : O(alphabet) = O(1) for 256 chars
 * Pitfalls: The left edge must never move backwards (use max with the old l), e.g. "abba";
 *           spaces and symbols are characters too; empty string.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> last(256, -1);  // last index where each byte was seen
        int best = 0, l = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            unsigned char c = s[r];
            l = max(l, last[c] + 1);
            last[c] = r;
            best = max(best, r - l + 1);
        }
        return best;
    }
};

int main() {
    Solution s;
    assert(s.lengthOfLongestSubstring("abcabcbb") == 3);
    assert(s.lengthOfLongestSubstring("bbbbb") == 1);
    assert(s.lengthOfLongestSubstring("pwwkew") == 3);
    assert(s.lengthOfLongestSubstring("") == 0);        // edge: empty
    assert(s.lengthOfLongestSubstring("abba") == 2);    // left edge must not move back
    assert(s.lengthOfLongestSubstring("a b!") == 4);    // spaces and symbols count
    cout << "0003-longest-substring-without-repeating-characters: OK\n";
}
