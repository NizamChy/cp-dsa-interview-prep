/*
 * Problem : Plus One (LeetCode 66)
 * Link    : https://leetcode.com/problems/plus-one/
 * Pattern : Math (digit arithmetic)
 * Level   : Easy
 *
 * Task    : A big number is given as a vector of its decimal digits (most significant first);
 *           return the digits of that number plus one.
 * Idea    : Converting to an integer overflows for long inputs, so add like on paper. Walk from
 *           the last digit: a digit below 9 just increments and we are done (no carry left);
 *           a 9 becomes 0 and the carry moves left. If every digit was 9 the answer is 1 followed
 *           by zeros, the only case where the length grows.
 * Time    : O(n)      Space : O(1) extra (O(n) only in the all-9s case)
 * Pitfalls: All nines (999 -> 1000); a single digit.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        for (int i = (int)digits.size() - 1; i >= 0; --i) {
            if (digits[i] < 9) { ++digits[i]; return digits; }
            digits[i] = 0;
        }
        digits.insert(digits.begin(), 1);
        return digits;
    }
};

int main() {
    Solution s;
    { vector<int> d{1, 2, 3}; assert((s.plusOne(d) == vector<int>{1, 2, 4})); }
    { vector<int> d{4, 3, 2, 1}; assert((s.plusOne(d) == vector<int>{4, 3, 2, 2})); }
    { vector<int> d{9}; assert((s.plusOne(d) == vector<int>{1, 0})); }              // edge
    { vector<int> d{9, 9, 9}; assert((s.plusOne(d) == vector<int>{1, 0, 0, 0})); }
    { vector<int> d{1, 9, 9}; assert((s.plusOne(d) == vector<int>{2, 0, 0})); }
    cout << "0066-plus-one: OK\n";
}
