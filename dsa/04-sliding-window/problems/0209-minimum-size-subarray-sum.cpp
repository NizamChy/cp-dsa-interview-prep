/*
 * Problem : Minimum Size Subarray Sum (LeetCode 209)
 * Link    : https://leetcode.com/problems/minimum-size-subarray-sum/
 * Pattern : Sliding Window (variable size, shrink while valid)
 * Level   : Medium
 *
 * Task    : All values are positive. Find the length of the shortest contiguous slice whose sum is at
 *           least target, or 0 if even the whole array falls short.
 * Idea    : All slices is O(n^2). Because every value is positive, extending a window only increases
 *           its sum and shrinking only decreases it. So: add nums[r]; while the sum reaches target,
 *           record the length and drop nums[l]. Why no window is missed: for each r we shrink until
 *           the window is just invalid, so the last valid [l, r] seen was the shortest ending at r.
 *           (Prefix sums + binary search is the O(n log n) alternative interviewers sometimes ask for.)
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Return 0 when no window works (not INT_MAX); this trick breaks with negative numbers
 *           (then use prefix sums + monotonic deque, LC 862).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int best = INT_MAX, l = 0;
        long long sum = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            sum += nums[r];
            while (sum >= target) {
                best = min(best, r - l + 1);
                sum -= nums[l++];
            }
        }
        return best == INT_MAX ? 0 : best;
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 3, 1, 2, 4, 3}; assert(s.minSubArrayLen(7, a) == 2); }        // [4,3]
    { vector<int> a{1, 4, 4}; assert(s.minSubArrayLen(4, a) == 1); }
    { vector<int> a{1, 1, 1, 1, 1, 1, 1, 1}; assert(s.minSubArrayLen(11, a) == 0); }   // edge: impossible
    { vector<int> a{1, 2, 3, 4, 5}; assert(s.minSubArrayLen(15, a) == 5); }            // whole array
    cout << "0209-minimum-size-subarray-sum: OK\n";
}
