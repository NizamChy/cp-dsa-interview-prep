/*
 * Problem : Interval List Intersections (LeetCode 986)
 * Link    : https://leetcode.com/problems/interval-list-intersections/
 * Pattern : Intervals / two pointers
 * Level   : Medium
 *
 * Task    : Two lists of closed intervals, each sorted and internally disjoint. Return all their overlaps.
 * Idea    : Two pointers. The overlap of A[i] and B[j] is [max starts, min ends] when that is non-empty.
 *           Then drop whichever interval ends first. Why that is safe: say A[i] ends first. Every later B
 *           interval starts after B[j] ends, which is at or after A[i]'s end, so none of them can touch A[i].
 *           The interval that ends later may still overlap the next interval of the other list, so keep it.
 * Time    : O(n + m)      Space : O(1) extra (output aside)
 * Pitfalls: Closed intervals: a single shared point ([5,5]) counts, so test lo <= hi. Either list may be empty.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList, vector<vector<int>>& secondList) {
        vector<vector<int>> res;
        size_t i = 0, j = 0;
        while (i < firstList.size() && j < secondList.size()) {
            int lo = max(firstList[i][0], secondList[j][0]);
            int hi = min(firstList[i][1], secondList[j][1]);
            if (lo <= hi) res.push_back({lo, hi});
            if (firstList[i][1] < secondList[j][1]) ++i;  // drop the one that ends first
            else ++j;
        }
        return res;
    }
};

int main() {
    Solution s;
    using VV = vector<vector<int>>;
    { VV a{{0, 2}, {5, 10}, {13, 23}, {24, 25}}, b{{1, 5}, {8, 12}, {15, 24}, {25, 26}};
      assert((s.intervalIntersection(a, b) == VV{{1, 2}, {5, 5}, {8, 10}, {15, 23}, {24, 24}, {25, 25}})); }
    { VV a{{1, 3}, {5, 9}}, b; assert((s.intervalIntersection(a, b) == VV{})); }        // edge: empty list
    { VV a{{1, 7}}, b{{3, 10}}; assert((s.intervalIntersection(a, b) == VV{{3, 7}})); }
    { VV a{{1, 2}}, b{{3, 4}}; assert((s.intervalIntersection(a, b) == VV{})); }        // disjoint
    cout << "0986-interval-list-intersections: OK\n";
}
