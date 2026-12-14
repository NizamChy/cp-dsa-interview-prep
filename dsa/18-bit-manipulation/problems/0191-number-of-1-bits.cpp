/*
 * Problem : Number of 1 Bits (LeetCode 191)
 * Link    : https://leetcode.com/problems/number-of-1-bits/
 * Pattern : Bit Manipulation (x & (x - 1))
 * Level   : Easy
 *
 * Task    : Count how many bits are set in the binary form of an integer (its Hamming weight).
 * Idea    : Checking all 32 bits is fine, but x & (x - 1) clears the lowest set bit, so the
 *           loop runs once per set bit (Kernighan's trick). In production use
 *           __builtin_popcount / std::bitset::count, which compile to one POPCNT instruction.
 * Time    : O(number of set bits) <= O(32)      Space : O(1)
 * Pitfalls: Shifting a negative signed int right is arithmetic (sign bit copies in, loop never
 *           ends) - convert to unsigned first.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int hammingWeight(int n) {
        unsigned x = static_cast<unsigned>(n);
        int bits = 0;
        while (x) {
            x &= x - 1;  // drop the lowest set bit
            ++bits;
        }
        return bits;
    }
};

int main() {
    Solution s;
    assert(s.hammingWeight(11) == 3);            // 1011
    assert(s.hammingWeight(128) == 1);           // 10000000
    assert(s.hammingWeight(2147483645) == 30);   // 0x7FFFFFFD
    assert(s.hammingWeight(0) == 0);             // edge: no bits
    assert(s.hammingWeight(-1) == 32);           // edge: all 32 bits set
    for (int v : {1, 7, 255, 1023, 123456789})
        assert(s.hammingWeight(v) == __builtin_popcount(static_cast<unsigned>(v)));
    cout << "0191-number-of-1-bits: OK\n";
}
