/*
 * Problem : Single Number (LeetCode 136)
 * Link    : https://leetcode.com/problems/single-number/
 * Pattern : Bit Manipulation (XOR)
 * Level   : Easy
 *
 * Task    : Every value in the array shows up exactly twice except one; return that lone value
 *           using linear time and constant extra memory.
 * Idea    : A hash set or sorting works but costs O(n) memory or O(n log n) time. XOR is
 *           associative and commutative, x ^ x = 0 and x ^ 0 = x, so XOR-ing everything cancels
 *           every pair and leaves the single value.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Negative numbers are fine (XOR works on the bit pattern); a one-element array.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int acc = 0;
        for (int v : nums) acc ^= v;
        return acc;
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 2, 1}; assert(s.singleNumber(a) == 1); }
    { vector<int> a{4, 1, 2, 1, 2}; assert(s.singleNumber(a) == 4); }
    { vector<int> a{1}; assert(s.singleNumber(a) == 1); }              // single element
    { vector<int> a{-3, 7, 7}; assert(s.singleNumber(a) == -3); }      // negative answer
    cout << "0136-single-number: OK\n";
}
