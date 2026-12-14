/*
 * Problem : Maximum Subarray (LeetCode 53)
 * Link    : https://leetcode.com/problems/maximum-subarray/
 * Pattern : Arrays (Kadane's algorithm, a 1-D DP)
 * Level   : Medium
 *
 * Task    : Find the largest sum of any non-empty contiguous slice of the array.
 * Idea    : Brute force over all slices is O(n^2) (O(n^3) without prefix sums). Kadane: let cur be the
 *           best sum of a slice ending at i. Either extend the previous slice or start fresh at i:
 *           cur = max(nums[i], cur + nums[i]). The answer is the max cur seen. A negative running sum
 *           can never help what comes next, which is why restarting is safe.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: All-negative input (answer is the largest single element, so do not start best at 0);
 *           a single element; follow-up asks for divide and conquer O(n log n) or the slice indices.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int cur = nums[0], best = nums[0];
        for (int i = 1; i < (int)nums.size(); i++) {
            cur = max(nums[i], cur + nums[i]);
            best = max(best, cur);
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> a{-2, 1, -3, 4, -1, 2, 1, -5, 4}; assert(s.maxSubArray(a) == 6); }  // [4,-1,2,1]
    { vector<int> a{1}; assert(s.maxSubArray(a) == 1); }
    { vector<int> a{5, 4, -1, 7, 8}; assert(s.maxSubArray(a) == 23); }                // whole array
    { vector<int> a{-3, -1, -2}; assert(s.maxSubArray(a) == -1); }                    // all negative
    cout << "0053-maximum-subarray: OK\n";
}
