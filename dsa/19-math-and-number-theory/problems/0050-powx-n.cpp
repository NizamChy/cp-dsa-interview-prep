/*
 * Problem : Pow(x, n) (LeetCode 50)
 * Link    : https://leetcode.com/problems/powx-n/
 * Pattern : Math (binary exponentiation)
 * Level   : Medium
 *
 * Task    : Compute x raised to an integer power n (n may be negative) without calling pow().
 * Idea    : Multiplying n times is O(n) - too slow for n ~ 2^31. Write n in binary:
 *           x^13 = x^8 * x^4 * x^1. Square the base each step (x, x^2, x^4, ...) and multiply it
 *           into the answer when the current bit of n is 1. That is O(log n) multiplications.
 *           For negative n compute (1/x)^|n|.
 * Time    : O(log n)      Space : O(1)
 * Pitfalls: n = INT_MIN: -n overflows int, so widen to long long first; n = 0 gives 1.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double myPow(double x, int n) {
        long long e = n;  // widen before negating
        if (e < 0) { x = 1.0 / x; e = -e; }
        double result = 1.0;
        while (e > 0) {
            if (e & 1) result *= x;
            x *= x;
            e >>= 1;
        }
        return result;
    }
};

int main() {
    Solution s;
    auto near = [](double a, double b) { return fabs(a - b) < 1e-9; };
    assert(near(s.myPow(2.0, 10), 1024.0));
    assert(near(s.myPow(2.1, 3), 9.261));
    assert(near(s.myPow(2.0, -2), 0.25));
    assert(near(s.myPow(5.0, 0), 1.0));            // edge: exponent 0
    assert(near(s.myPow(1.0, INT_MIN), 1.0));      // edge: INT_MIN exponent
    assert(near(s.myPow(2.0, INT_MIN), 0.0));      // underflows to 0
    assert(near(s.myPow(-2.0, 3), -8.0));
    cout << "0050-powx-n: OK\n";
}
