/*
 * Problem : Sum of Two Integers (LeetCode 371)
 * Link    : https://leetcode.com/problems/sum-of-two-integers/
 * Pattern : Bit Manipulation (adder circuit)
 * Level   : Medium
 *
 * Task    : Add two integers without using the + or - operators.
 * Idea    : Binary addition = sum without carry (a ^ b) plus the carry ((a & b) << 1). Repeat
 *           with those two numbers until the carry is zero; each round pushes the carry one
 *           position left, so at most 32 rounds. Two's complement makes negatives work too.
 * Time    : O(32)      Space : O(1)
 * Pitfalls: Left-shifting a negative signed int is undefined before C++20 - do the carry
 *           shift on unsigned. In Python you must mask to 32 bits; in C++ the type does it.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int getSum(int a, int b) {
        while (b != 0) {
            unsigned carry = (static_cast<unsigned>(a) & static_cast<unsigned>(b)) << 1;
            a ^= b;
            b = static_cast<int>(carry);
        }
        return a;
    }
};

int main() {
    Solution s;
    assert(s.getSum(1, 2) == 3);
    assert(s.getSum(2, 3) == 5);
    assert(s.getSum(-1, 1) == 0);        // carry ripples through all 32 bits
    assert(s.getSum(-5, -7) == -12);     // both negative
    assert(s.getSum(0, 0) == 0);         // edge
    assert(s.getSum(1000, -1000) == 0);
    cout << "0371-sum-of-two-integers: OK\n";
}
