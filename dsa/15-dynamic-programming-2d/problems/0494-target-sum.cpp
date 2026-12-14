/*
 * Problem : Target Sum (LeetCode 494)
 * Link    : https://leetcode.com/problems/target-sum/
 * Pattern : Dynamic Programming (2D) / 0-1 knapsack counting
 * Level   : Medium
 *
 * Task    : Put a + or - in front of every number; count sign choices whose total equals target.
 * Idea    : Let P = sum of the "+" numbers. Then P - (total - P) = target, so P = (total + target) / 2.
 *           The question becomes "how many subsets sum to P", a 0/1 knapsack count (iterate sums downward).
 *           Brute force is 2^n sign assignments; memo on (index, running sum) is O(n * total) as well.
 * Time    : O(n * P)      Space : O(P)
 * Pitfalls: total + target odd, or |target| > total -> 0 (also prevents a negative P).
 *           Zeros double the count (+0 and -0 are different choices); the downward loop handles it since
 *           ways[t] += ways[t - 0] doubles every cell.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (abs(target) > total || (total + target) % 2 != 0) return 0;
        int goal = (total + target) / 2;
        vector<int> ways(goal + 1, 0);
        ways[0] = 1;
        for (int x : nums)
            for (int t = goal; t >= x; --t)  // downward: each number used once
                ways[t] += ways[t - x];
        return ways[goal];
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 1, 1, 1, 1}; assert(s.findTargetSumWays(a, 3) == 5); }
    { vector<int> a{1}; assert(s.findTargetSumWays(a, 1) == 1); }
    { vector<int> a{1}; assert(s.findTargetSumWays(a, 2) == 0); }        // edge: unreachable
    { vector<int> a{0, 0, 0, 0, 0, 0, 0, 0, 1}; assert(s.findTargetSumWays(a, 1) == 256); }  // zeros double
    { vector<int> a{1, 2, 1}; assert(s.findTargetSumWays(a, 0) == 2); }  // +1-2+1, -1+2-1
    { vector<int> a{100}; assert(s.findTargetSumWays(a, -200) == 0); }   // |target| > total
    cout << "0494-target-sum: OK\n";
}
