/*
 * Problem : Two Sum II - Input Array Is Sorted (LeetCode 167)
 * Link    : https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 * Pattern : Two Pointers (opposite ends)
 * Level   : Medium
 *
 * Task    : In a non-decreasing array, return the 1-based positions of the two entries that add up to
 *           the target, using constant extra memory (exactly one answer exists).
 * Idea    : A hash map would work but needs O(n) memory, and binary search per element is O(n log n).
 *           Start with l at the smallest and r at the largest value. If the sum is too small, the
 *           only way to grow it is to move l right; if too big, move r left. Why it is safe: when
 *           sum < target, a[l] plus ANY element (all <= a[r]) is also too small, so a[l] can never be
 *           in the answer and we discard it. Symmetric for r. Each step discards one element.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Answer is 1-based; negative numbers and duplicates; overflow of a[l] + a[r] near INT_MAX
 *           (use long long to be safe).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0, r = (int)numbers.size() - 1;
        while (l < r) {
            long long sum = (long long)numbers[l] + numbers[r];
            if (sum == target) return {l + 1, r + 1};
            if (sum < target) l++;
            else r--;
        }
        return {};
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 7, 11, 15}; assert((s.twoSum(a, 9) == vector<int>{1, 2})); }
    { vector<int> a{2, 3, 4}; assert((s.twoSum(a, 6) == vector<int>{1, 3})); }
    { vector<int> a{-1, 0}; assert((s.twoSum(a, -1) == vector<int>{1, 2})); }        // edge: n = 2, negatives
    { vector<int> a{1, 3, 3, 9}; assert((s.twoSum(a, 6) == vector<int>{2, 3})); }    // duplicates
    cout << "0167-two-sum-ii-input-array-is-sorted: OK\n";
}
