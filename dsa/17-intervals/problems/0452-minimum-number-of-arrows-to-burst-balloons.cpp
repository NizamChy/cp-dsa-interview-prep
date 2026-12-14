/*
 * Problem : Minimum Number of Arrows to Burst Balloons (LeetCode 452)
 * Link    : https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/
 * Pattern : Intervals / greedy by end
 * Level   : Medium
 *
 * Task    : Balloons are closed x-intervals; a vertical arrow at x bursts every balloon containing x.
 *           Find the fewest arrows that burst them all.
 * Idea    : Sort by end. The balloon that ends first must be hit somewhere in it; shooting at its END hits
 *           it and every other balloon that has already started by then - any point further left hits a
 *           subset of those. Shoot, skip all balloons with start <= that x, repeat. Same greedy as LC 435,
 *           with "touching counts as overlap" because intervals are closed.
 * Time    : O(n log n)      Space : O(1) extra
 * Pitfalls: Coordinates span the full int range: sort with a comparator (a[1] < b[1]), never a[1] - b[1].
 *           Touching balloons ([1,2],[2,3]) share an arrow, so the test is start > arrow for a new arrow.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int arrows = 0;
        long long x = LLONG_MIN;  // position of the last arrow
        for (const auto& p : points)
            if (p[0] > x) {       // not hit by the last arrow
                ++arrows;
                x = p[1];
            }
        return arrows;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{10, 16}, {2, 8}, {1, 6}, {7, 12}}; assert(s.findMinArrowShots(a) == 2); }  // x=6, x=12
    { VV a{{1, 2}, {3, 4}, {5, 6}, {7, 8}}; assert(s.findMinArrowShots(a) == 4); }
    { VV a{{1, 2}, {2, 3}, {3, 4}, {4, 5}}; assert(s.findMinArrowShots(a) == 2); }     // touching shares
    { VV a{{INT_MIN, INT_MAX}}; assert(s.findMinArrowShots(a) == 1); }         // edge: extreme values
    { VV a{{INT_MIN, INT_MIN + 1}, {INT_MAX - 1, INT_MAX}}; assert(s.findMinArrowShots(a) == 2); }
    cout << "0452-minimum-number-of-arrows-to-burst-balloons: OK\n";
}
