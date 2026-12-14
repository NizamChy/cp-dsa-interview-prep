/*
 * Problem : House Robber (LeetCode 198)
 * Link    : https://leetcode.com/problems/house-robber/
 * Pattern : Dynamic Programming (1D)
 * Level   : Medium
 *
 * Task    : Pick a subset of houses along a street with no two neighbours both picked; maximise the total value.
 * Idea    : For the first i houses, either skip house i (best(i-1)) or take it (best(i-2) + nums[i]).
 *           Brute force tries all 2^n non-adjacent subsets. The recurrence only looks two back, so O(1) space.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Greedy "take every other house" fails ([2,1,1,2] -> 4, not 3). Single house.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rob(vector<int>& nums) {
        int skip = 0, take = 0;  // best up to i-2, best up to i-1
        for (int x : nums) {
            int cur = max(take, skip + x);
            skip = take;
            take = cur;
        }
        return take;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 2, 3, 1}; assert(s.rob(a) == 4); }
    { vector<int> a{2, 7, 9, 3, 1}; assert(s.rob(a) == 12); }
    { vector<int> a{2, 1, 1, 2}; assert(s.rob(a) == 4); }   // alternating greedy would give 3
    { vector<int> a{5}; assert(s.rob(a) == 5); }            // edge: one house
    cout << "0198-house-robber: OK\n";
}
