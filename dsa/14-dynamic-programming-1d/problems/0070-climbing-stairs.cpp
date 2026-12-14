/*
 * Problem : Climbing Stairs (LeetCode 70)
 * Link    : https://leetcode.com/problems/climbing-stairs/
 * Pattern : Dynamic Programming (1D)
 * Level   : Easy
 *
 * Task    : Count the distinct ways to reach step n when every move climbs either 1 or 2 steps.
 * Idea    : The last move onto step i came from i-1 or i-2, so ways(i) = ways(i-1) + ways(i-2): Fibonacci.
 *           Plain recursion recomputes subproblems and is O(2^n); tabulating bottom-up makes it O(n),
 *           and since only the last two values are read we keep two variables instead of an array.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Base cases ways(1)=1, ways(2)=2. n=45 still fits in int (1836311903); n=46+ would not.
 *           Follow-up: O(log n) with 2x2 matrix exponentiation.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int climbStairs(int n) {
        int a = 1, b = 1;  // ways(i-2), ways(i-1), starting at ways(0)=1, ways(1)=1
        for (int i = 2; i <= n; ++i) {
            int c = a + b;
            a = b;
            b = c;
        }
        return b;
    }
};

int main() {
    Solution s;
    assert(s.climbStairs(1) == 1);   // edge: single step
    assert(s.climbStairs(2) == 2);
    assert(s.climbStairs(3) == 3);
    assert(s.climbStairs(5) == 8);
    assert(s.climbStairs(45) == 1836311903);  // largest LeetCode input
    cout << "0070-climbing-stairs: OK\n";
}
