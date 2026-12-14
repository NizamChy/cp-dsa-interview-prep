/*
 * Problem : Remove Covered Intervals (LeetCode 1288)
 * Link    : https://leetcode.com/problems/remove-covered-intervals/
 * Pattern : Intervals / sort by start, tie-break by end descending
 * Level   : Medium
 *
 * Task    : An interval is covered if another one contains it ([c,d] covers [a,b] when c <= a and b <= d).
 *           Count the intervals that are not covered.
 * Idea    : Sort by start ascending, and for equal starts by end DESCENDING. Then every interval that could
 *           cover the current one comes earlier, so it is covered iff its end <= the max end seen so far.
 *           The tie-break matters: with [1,2] before [1,4], [1,2] would wrongly survive.
 *           Comparing all pairs is O(n^2).
 * Time    : O(n log n)      Space : O(1) extra
 * Pitfalls: The equal-start tie-break. Intervals are distinct on LeetCode, so no exact duplicates to worry about.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int kept = 0, maxEnd = INT_MIN;
        for (const auto& iv : intervals)
            if (iv[1] > maxEnd) {  // sticks out past everything that started earlier -> not covered
                ++kept;
                maxEnd = iv[1];
            }
        return kept;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{1, 4}, {3, 6}, {2, 8}}; assert(s.removeCoveredIntervals(a) == 2); }   // [3,6] inside [2,8]
    { VV a{{1, 4}, {2, 3}}; assert(s.removeCoveredIntervals(a) == 1); }
    { VV a{{1, 2}, {1, 4}, {3, 4}}; assert(s.removeCoveredIntervals(a) == 1); }   // same-start tie-break
    { VV a{{0, 10}}; assert(s.removeCoveredIntervals(a) == 1); }                 // edge: single interval
    { VV a{{1, 2}, {3, 4}}; assert(s.removeCoveredIntervals(a) == 2); }          // disjoint
    cout << "1288-remove-covered-intervals: OK\n";
}
