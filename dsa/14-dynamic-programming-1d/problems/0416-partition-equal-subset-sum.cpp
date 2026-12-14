/*
 * Problem : Partition Equal Subset Sum (LeetCode 416)
 * Link    : https://leetcode.com/problems/partition-equal-subset-sum/
 * Pattern : Dynamic Programming (1D) / 0-1 knapsack
 * Level   : Medium
 *
 * Task    : Decide whether the array splits into two groups with equal sums.
 * Idea    : Equivalent to: is there a subset summing to total/2? (odd total -> impossible.) 0/1 knapsack on
 *           a boolean array reach[s]; for each number iterate s DOWNWARD so each item is used at most once.
 *           Brute force is 2^n subsets. A bitset (reach |= reach << x) does the same thing 64x faster.
 * Time    : O(n * total/2)      Space : O(total/2)
 * Pitfalls: Iterating s upward turns 0/1 into unbounded knapsack (reuses the same number). Odd sum.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;
        int half = total / 2;
        vector<bool> reach(half + 1, false);
        reach[0] = true;
        for (int x : nums)
            for (int t = half; t >= x; --t)  // downward: each number used at most once
                if (reach[t - x]) reach[t] = true;
        return reach[half];
    }

    bool canPartitionBitset(vector<int>& nums) {  // same idea, word-parallel
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;
        bitset<10001> reach;  // LeetCode bound: sum <= 200 * 100, so half <= 10000
        reach[0] = 1;
        for (int x : nums) reach |= reach << x;
        return reach[total / 2];
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, bool>> tests = {
        {{1, 5, 11, 5}, true},   // {1,5,5} vs {11}
        {{1, 2, 3, 5}, false},   // sum 11 is odd
        {{1}, false},            // edge: single element
        {{2, 2}, true},
        {{1, 2, 5}, false},      // even sum 8 but no subset hits 4
        {{3, 3, 3, 4, 5}, true}, // {3,3,3} vs {4,5}
    };
    for (auto& [a, want] : tests) {
        assert(s.canPartition(a) == want);
        assert(s.canPartitionBitset(a) == want);
    }
    cout << "0416-partition-equal-subset-sum: OK\n";
}
