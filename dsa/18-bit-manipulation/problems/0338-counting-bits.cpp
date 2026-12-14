/*
 * Problem : Counting Bits (LeetCode 338)
 * Link    : https://leetcode.com/problems/counting-bits/
 * Pattern : Bit Manipulation + DP
 * Level   : Easy
 *
 * Task    : For every integer i from 0 to n, report how many 1 bits it has.
 * Idea    : Popcounting each number is O(n log n). Reuse smaller answers instead: i >> 1 drops
 *           the last bit, so bits(i) = bits(i >> 1) + (i & 1). (Equivalent:
 *           bits(i) = bits(i & (i - 1)) + 1.)
 * Time    : O(n)      Space : O(n) for the output
 * Pitfalls: n = 0 must return {0}; the table needs n + 1 entries.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> ans(n + 1, 0);
        for (int i = 1; i <= n; ++i) ans[i] = ans[i >> 1] + (i & 1);
        return ans;
    }
};

int main() {
    Solution s;
    assert((s.countBits(2) == vector<int>{0, 1, 1}));
    assert((s.countBits(5) == vector<int>{0, 1, 1, 2, 1, 2}));
    assert((s.countBits(0) == vector<int>{0}));  // edge
    {
        vector<int> big = s.countBits(1000);
        for (int i = 0; i <= 1000; ++i) assert(big[i] == __builtin_popcount(i));
    }
    cout << "0338-counting-bits: OK\n";
}
