/*
 * Problem : House Robber II (LeetCode 213)
 * Link    : https://leetcode.com/problems/house-robber-ii/
 * Pattern : Dynamic Programming (1D)
 * Level   : Medium
 *
 * Task    : Same as House Robber, but the houses form a circle, so the first and last are also neighbours.
 * Idea    : First and last can't both be taken, so the answer is the better of two linear problems:
 *           houses [0..n-2] and houses [1..n-1]. Each is the O(1)-space House Robber scan.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: n == 1 must return nums[0] (both ranges would be empty). Reuse a range helper, don't copy arrays.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int robRange(const vector<int>& nums, int lo, int hi) {  // inclusive range
        int skip = 0, take = 0;
        for (int i = lo; i <= hi; ++i) {
            int cur = max(take, skip + nums[i]);
            skip = take;
            take = cur;
        }
        return take;
    }

public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];
        return max(robRange(nums, 0, n - 2), robRange(nums, 1, n - 1));
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 3, 2}; assert(s.rob(a) == 3); }
    { vector<int> a{1, 2, 3, 1}; assert(s.rob(a) == 4); }
    { vector<int> a{1, 2, 3}; assert(s.rob(a) == 3); }
    { vector<int> a{7}; assert(s.rob(a) == 7); }           // edge: single house
    { vector<int> a{200, 3, 140, 20, 10}; assert(s.rob(a) == 340); }
    cout << "0213-house-robber-ii: OK\n";
}
