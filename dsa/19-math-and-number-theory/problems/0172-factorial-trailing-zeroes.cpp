/*
 * Problem : Factorial Trailing Zeroes (LeetCode 172)
 * Link    : https://leetcode.com/problems/factorial-trailing-zeroes/
 * Pattern : Number theory (Legendre's formula)
 * Level   : Medium
 *
 * Task    : Count the zeros at the end of n! without computing n!.
 * Idea    : Each trailing zero is a factor 10 = 2 * 5, and n! has far more 2s than 5s, so count
 *           the 5s. Every multiple of 5 gives one, every multiple of 25 one more, of 125 one more,
 *           ... so the answer is n/5 + n/25 + n/125 + ... (Legendre's formula for p = 5).
 * Time    : O(log_5 n)      Space : O(1)
 * Pitfalls: Multiplying the power of 5 can overflow int - divide n instead; n = 0 gives 0.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int trailingZeroes(int n) {
        int zeros = 0;
        while (n > 0) {
            n /= 5;
            zeros += n;
        }
        return zeros;
    }
};

int main() {
    Solution s;
    assert(s.trailingZeroes(3) == 0);
    assert(s.trailingZeroes(5) == 1);
    assert(s.trailingZeroes(0) == 0);         // edge: 0! = 1
    assert(s.trailingZeroes(25) == 6);        // 25 contributes two 5s
    assert(s.trailingZeroes(10000) == 2499);
    assert(s.trailingZeroes(INT_MAX) == 536870902);
    cout << "0172-factorial-trailing-zeroes: OK\n";
}
