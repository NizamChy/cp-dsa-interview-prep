/*
 * Problem : Reverse Integer (LeetCode 7)
 * Link    : https://leetcode.com/problems/reverse-integer/
 * Pattern : Math / Overflow handling
 * Level   : Medium
 *
 * Task    : Reverse the decimal digits of a 32-bit signed integer, returning 0 if the result
 *           does not fit in 32 bits. Pretend 64-bit integers are unavailable.
 * Idea    : Pop the last digit (x % 10) and push it onto the result (r * 10 + d). Before the
 *           push, check r against INT_MAX / 10 and INT_MIN / 10 so the multiplication can never
 *           overflow. In C++ % keeps the sign of x, so negatives need no special case.
 * Time    : O(digits) = O(10)      Space : O(1)
 * Pitfalls: INT_MIN cannot be negated; trailing zeros vanish (120 -> 21); the overflow check
 *           must happen before r * 10, not after.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int reverse(int x) {
        int r = 0;
        while (x != 0) {
            int d = x % 10;  // negative when x is negative
            x /= 10;
            if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
            if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
            r = r * 10 + d;
        }
        return r;
    }
};

int main() {
    Solution s;
    assert(s.reverse(123) == 321);
    assert(s.reverse(-123) == -321);
    assert(s.reverse(120) == 21);
    assert(s.reverse(0) == 0);
    assert(s.reverse(1534236469) == 0);           // 9646324351 overflows
    assert(s.reverse(INT_MIN) == 0);              // edge: -8463847412 overflows
    assert(s.reverse(1463847412) == 2147483641);  // just fits
    cout << "0007-reverse-integer: OK\n";
}
