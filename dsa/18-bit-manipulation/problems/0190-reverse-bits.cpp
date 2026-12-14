/*
 * Problem : Reverse Bits (LeetCode 190)
 * Link    : https://leetcode.com/problems/reverse-bits/
 * Pattern : Bit Manipulation
 * Level   : Easy
 *
 * Task    : Mirror the 32 bits of an unsigned integer (bit 0 becomes bit 31 and so on).
 * Idea    : Pop the lowest bit of n and push it onto the result 32 times. Follow-up "called many
 *           times": swap halves, then quarters, ... with masks (5 steps, branch-free), or cache
 *           reversed bytes in a 256-entry table and combine 4 lookups.
 * Time    : O(32)      Space : O(1)
 * Pitfalls: Use unsigned types - left-shifting into the sign bit of a signed int is a bug
 *           magnet; loop exactly 32 times even after n becomes 0 (leading zeros matter).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    uint32_t reverseBits(uint32_t n) {
        uint32_t r = 0;
        for (int i = 0; i < 32; ++i) {
            r = (r << 1) | (n & 1u);
            n >>= 1;
        }
        return r;
    }

    // Divide and conquer: swap 16-bit halves, then bytes, nibbles, pairs, single bits.
    uint32_t reverseBitsMasks(uint32_t n) {
        n = (n >> 16) | (n << 16);
        n = ((n & 0xFF00FF00u) >> 8) | ((n & 0x00FF00FFu) << 8);
        n = ((n & 0xF0F0F0F0u) >> 4) | ((n & 0x0F0F0F0Fu) << 4);
        n = ((n & 0xCCCCCCCCu) >> 2) | ((n & 0x33333333u) << 2);
        n = ((n & 0xAAAAAAAAu) >> 1) | ((n & 0x55555555u) << 1);
        return n;
    }
};

int main() {
    Solution s;
    assert(s.reverseBits(43261596u) == 964176192u);
    assert(s.reverseBits(4294967293u) == 3221225471u);
    assert(s.reverseBits(0u) == 0u);                 // edge
    assert(s.reverseBits(1u) == 2147483648u);        // lowest bit becomes highest
    for (uint32_t v : {0u, 1u, 43261596u, 4294967293u, 0xDEADBEEFu, 0x80000000u})
        assert(s.reverseBitsMasks(v) == s.reverseBits(v));
    cout << "0190-reverse-bits: OK\n";
}
