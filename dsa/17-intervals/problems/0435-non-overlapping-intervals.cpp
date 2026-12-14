/*
 * Problem : Non-overlapping Intervals (LeetCode 435)
 * Link    : https://leetcode.com/problems/non-overlapping-intervals/
 * Pattern : Intervals / greedy by end (activity selection)
 * Level   : Medium
 *
 * Task    : Remove the fewest intervals so the rest don't overlap (sharing an endpoint is allowed).
 * Idea    : Equivalent to keeping the MOST non-overlapping intervals. Sort by end; always keep the interval
 *           that finishes first among those compatible with what's kept. Exchange argument: in any optimal
 *           set, swap its first interval for the earliest-ending one - it ends no later, so nothing after
 *           it breaks. Answer = n - kept. Sorting by start and DP is O(n^2) or O(n log n) with more code.
 * Time    : O(n log n)      Space : O(1) extra (besides the sort)
 * Pitfalls: Sort by END, not start. Touching ([1,2],[2,3]) is NOT an overlap here, hence ">=".
 *           Compare ends with a comparator, never by subtraction (overflow on extreme values).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int kept = 0;
        long long lastEnd = LLONG_MIN;
        for (const auto& iv : intervals)
            if (iv[0] >= lastEnd) {  // compatible with everything kept so far
                ++kept;
                lastEnd = iv[1];
            }
        return (int)intervals.size() - kept;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{1, 2}, {2, 3}, {3, 4}, {1, 3}}; assert(s.eraseOverlapIntervals(a) == 1); }
    { VV a{{1, 2}, {1, 2}, {1, 2}}; assert(s.eraseOverlapIntervals(a) == 2); }
    { VV a{{1, 2}, {2, 3}}; assert(s.eraseOverlapIntervals(a) == 0); }            // touching is fine
    { VV a{{5, 9}}; assert(s.eraseOverlapIntervals(a) == 0); }                    // edge: single interval
    { VV a{{1, 100}, {11, 22}, {1, 11}, {2, 12}}; assert(s.eraseOverlapIntervals(a) == 2); }
    cout << "0435-non-overlapping-intervals: OK\n";
}
