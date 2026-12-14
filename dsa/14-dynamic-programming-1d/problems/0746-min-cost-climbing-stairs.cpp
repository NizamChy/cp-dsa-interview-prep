/*
 * Problem : Min Cost Climbing Stairs (LeetCode 746)
 * Link    : https://leetcode.com/problems/min-cost-climbing-stairs/
 * Pattern : Dynamic Programming (1D)
 * Level   : Easy
 *
 * Task    : Each step has a fee you pay when you stand on it; from a step you may go up 1 or 2. You may start
 *           on step 0 or step 1. Find the cheapest way to get past the last step.
 * Idea    : best(i) = min cost to stand on the "floor" position i = min(best(i-1)+cost[i-1], best(i-2)+cost[i-2]),
 *           with best(0)=best(1)=0 because we may start on either. Answer is best(n). Only two values are live.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: The top is index n (past the array), not n-1. Free starting at index 1 is easy to forget.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        int a = 0, b = 0;  // best(i-2), best(i-1)
        for (int i = 2; i <= n; ++i) {
            int c = min(b + cost[i - 1], a + cost[i - 2]);
            a = b;
            b = c;
        }
        return b;
    }
};

int main() {
    Solution s;
    { vector<int> c{10, 15, 20}; assert(s.minCostClimbingStairs(c) == 15); }
    { vector<int> c{1, 100, 1, 1, 1, 100, 1, 1, 100, 1}; assert(s.minCostClimbingStairs(c) == 6); }
    { vector<int> c{5, 3}; assert(s.minCostClimbingStairs(c) == 3); }   // edge: two steps, jump from index 1
    { vector<int> c{0, 0}; assert(s.minCostClimbingStairs(c) == 0); }
    cout << "0746-min-cost-climbing-stairs: OK\n";
}
