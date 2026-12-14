/*
 * Problem : Bitwise AND of Numbers Range (LeetCode 201)
 * Link    : https://leetcode.com/problems/bitwise-and-of-numbers-range/
 * Pattern : Bit Manipulation (common prefix)
 * Level   : Medium
 *
 * Task    : Return the AND of every integer in the inclusive range [left, right].
 * Idea    : Looping over the range is up to 2^31 steps. Any bit below the highest position where
 *           left and right differ flips somewhere in the range, so it ends up 0; the answer is
 *           the common binary prefix of left and right. Clearing right's lowest set bit while
 *           right > left reaches that prefix (or shift both right until equal, then shift back).
 * Time    : O(32)      Space : O(1)
 * Pitfalls: left == right (answer is left); left = 0; right = INT_MAX (no overflow because we
 *           only ever decrease right).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        while (right > left) right &= right - 1;
        return right;
    }
};

int main() {
    Solution s;
    assert(s.rangeBitwiseAnd(5, 7) == 4);
    assert(s.rangeBitwiseAnd(0, 0) == 0);                 // edge
    assert(s.rangeBitwiseAnd(1, 2147483647) == 0);
    assert(s.rangeBitwiseAnd(12, 15) == 12);              // 1100..1111 share 11xx
    assert(s.rangeBitwiseAnd(7, 7) == 7);                 // single value
    for (int l = 0; l < 40; ++l)                          // brute-force cross-check
        for (int r = l; r < 40; ++r) {
            int acc = l;
            for (int v = l + 1; v <= r; ++v) acc &= v;
            assert(s.rangeBitwiseAnd(l, r) == acc);
        }
    cout << "0201-bitwise-and-of-numbers-range: OK\n";
}
