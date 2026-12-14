/*
 * Problem : Single Number II (LeetCode 137)
 * Link    : https://leetcode.com/problems/single-number-ii/
 * Pattern : Bit Manipulation (per-bit counting mod 3)
 * Level   : Medium
 *
 * Task    : Every value appears three times except one value that appears once; find it in
 *           linear time with constant extra memory.
 * Idea    : Count, for each of the 32 bit positions, how many numbers have it set; mod 3 the
 *           tripled values vanish and the remainder is the lone value's bit. The compact form
 *           keeps that per-bit counter (0, 1, 2) in two masks `ones` and `twos` - a tiny state
 *           machine updated with XOR/AND so all 32 counters advance in parallel.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Negative answers (bit 31 must be restored - with unsigned/int bit ops it is);
 *           generalises to "every value k times": count bits mod k.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ones = 0, twos = 0;  // bits seen 1 (mod 3) times, bits seen 2 (mod 3) times
        for (int x : nums) {
            ones = (ones ^ x) & ~twos;
            twos = (twos ^ x) & ~ones;
        }
        return ones;
    }

    // Easier to explain first: explicit per-bit count mod 3.
    int singleNumberCounting(vector<int>& nums) {
        unsigned result = 0;
        for (int b = 0; b < 32; ++b) {
            int cnt = 0;
            for (int x : nums) cnt += (static_cast<unsigned>(x) >> b) & 1u;
            if (cnt % 3) result |= 1u << b;
        }
        return static_cast<int>(result);
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 2, 3, 2}; assert(s.singleNumber(a) == 3); assert(s.singleNumberCounting(a) == 3); }
    { vector<int> a{0, 1, 0, 1, 0, 1, 99}; assert(s.singleNumber(a) == 99); assert(s.singleNumberCounting(a) == 99); }
    { vector<int> a{7}; assert(s.singleNumber(a) == 7); assert(s.singleNumberCounting(a) == 7); }  // edge
    {   // negative answer and negative triples
        vector<int> a{-2, -2, 1, 1, 4, 1, 4, 4, -4, -2};
        assert(s.singleNumber(a) == -4);
        assert(s.singleNumberCounting(a) == -4);
    }
    { vector<int> a{INT_MIN, INT_MIN, INT_MIN, 5}; assert(s.singleNumber(a) == 5); }
    cout << "0137-single-number-ii: OK\n";
}
