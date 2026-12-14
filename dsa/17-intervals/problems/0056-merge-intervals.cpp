/*
 * Problem : Merge Intervals (LeetCode 56)
 * Link    : https://leetcode.com/problems/merge-intervals/
 * Pattern : Intervals / sort by start
 * Level   : Medium
 *
 * Task    : Combine every group of overlapping intervals into one and return the result.
 * Idea    : After sorting by start, any interval that overlaps the current merged block must start no later
 *           than the block's end - and once one interval starts after the block's end, every later one does
 *           too (starts only grow). So a single pass either extends the last block or opens a new one.
 *           Comparing every pair is O(n^2) and needs repeated passes.
 * Time    : O(n log n)      Space : O(n) for the output (sort is in place)
 * Pitfalls: Extend with max(end, cur end) - a short interval inside a long one must not shrink it ([1,4],[2,3]).
 *           Touching intervals ([1,4],[4,5]) merge on LeetCode.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> res;
        for (const auto& iv : intervals) {
            if (!res.empty() && iv[0] <= res.back()[1])
                res.back()[1] = max(res.back()[1], iv[1]);
            else
                res.push_back(iv);
        }
        return res;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{1, 3}, {2, 6}, {8, 10}, {15, 18}}; assert((s.merge(a) == VV{{1, 6}, {8, 10}, {15, 18}})); }
    { VV a{{1, 4}, {4, 5}}; assert((s.merge(a) == VV{{1, 5}})); }   // touching
    { VV a{{1, 4}}; assert((s.merge(a) == VV{{1, 4}})); }           // edge: single interval
    { VV a{{1, 4}, {0, 4}}; assert((s.merge(a) == VV{{0, 4}})); }   // unsorted input
    { VV a{{1, 4}, {2, 3}}; assert((s.merge(a) == VV{{1, 4}})); }   // nested: don't shrink
    cout << "0056-merge-intervals: OK\n";
}
