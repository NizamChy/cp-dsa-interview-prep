/*
 * Problem : Insert Interval (LeetCode 57)
 * Link    : https://leetcode.com/problems/insert-interval/
 * Pattern : Intervals
 * Level   : Medium
 *
 * Task    : Given sorted, non-overlapping intervals and one new interval, insert it and merge as needed.
 * Idea    : The list is already sorted, so it splits into three runs: intervals ending before the new one
 *           starts (copy), intervals overlapping it (absorb by widening to min start / max end), and
 *           intervals starting after it ends (copy). One linear pass, no sort needed.
 *           Re-sorting and running Merge Intervals would be O(n log n).
 * Time    : O(n)      Space : O(n) for the output
 * Pitfalls: Touching endpoints ([1,2] and [2,3]) overlap here. Empty input list. New interval at either end.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> res;
        int i = 0, n = intervals.size();
        int lo = newInterval[0], hi = newInterval[1];
        while (i < n && intervals[i][1] < lo) res.push_back(intervals[i++]);  // strictly before
        while (i < n && intervals[i][0] <= hi) {                              // overlapping
            lo = min(lo, intervals[i][0]);
            hi = max(hi, intervals[i][1]);
            ++i;
        }
        res.push_back({lo, hi});
        while (i < n) res.push_back(intervals[i++]);                          // strictly after
        return res;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{1, 3}, {6, 9}}; vector<int> x{2, 5}; assert((s.insert(a, x) == VV{{1, 5}, {6, 9}})); }
    { VV a{{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}; vector<int> x{4, 8};
      assert((s.insert(a, x) == VV{{1, 2}, {3, 10}, {12, 16}})); }
    { VV a; vector<int> x{5, 7}; assert((s.insert(a, x) == VV{{5, 7}})); }                 // edge: empty list
    { VV a{{1, 5}}; vector<int> x{6, 8}; assert((s.insert(a, x) == VV{{1, 5}, {6, 8}})); }  // goes at the end
    { VV a{{3, 5}}; vector<int> x{1, 2}; assert((s.insert(a, x) == VV{{1, 2}, {3, 5}})); }  // goes at the front
    { VV a{{1, 2}}; vector<int> x{2, 3}; assert((s.insert(a, x) == VV{{1, 3}})); }          // touching merges
    cout << "0057-insert-interval: OK\n";
}
