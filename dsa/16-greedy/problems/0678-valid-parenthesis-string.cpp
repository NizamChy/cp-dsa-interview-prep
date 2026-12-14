/*
 * Problem : Valid Parenthesis String (LeetCode 678)
 * Link    : https://leetcode.com/problems/valid-parenthesis-string/
 * Pattern : Greedy / range tracking
 * Level   : Medium
 *
 * Task    : '*' may act as '(', ')' or nothing. Can the string be a balanced parenthesis string?
 * Idea    : Instead of branching on each '*' (3^k), track the RANGE [lo, hi] of possible open-count values.
 *           '(' -> both +1; ')' -> both -1; '*' -> lo-1, hi+1. If hi < 0, even treating every '*' as '('
 *           can't save us. Clamp lo at 0 (a negative count is never a valid state, so drop those choices).
 *           Every integer in [lo, hi] is achievable, so valid iff 0 is in range at the end, i.e. lo == 0.
 *           DP over (index, open count) is O(n^2) and also correct.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Forgetting the clamp makes "(*)" style strings fail. ")(" must be false (hi < 0 at once).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        int lo = 0, hi = 0;  // min / max possible number of unmatched '('
        for (char c : s) {
            if (c == '(') { ++lo; ++hi; }
            else if (c == ')') { --lo; --hi; }
            else { --lo; ++hi; }
            if (hi < 0) return false;
            lo = max(lo, 0);
        }
        return lo == 0;
    }
};

int main() {
    Solution s;
    assert(s.checkValidString("()"));
    assert(s.checkValidString("(*)"));
    assert(s.checkValidString("(*))"));
    assert(!s.checkValidString(")("));       // order matters
    assert(!s.checkValidString("(((*)"));    // too many '('
    assert(s.checkValidString(""));          // edge: empty is balanced
    assert(s.checkValidString("*"));
    cout << "0678-valid-parenthesis-string: OK\n";
}
