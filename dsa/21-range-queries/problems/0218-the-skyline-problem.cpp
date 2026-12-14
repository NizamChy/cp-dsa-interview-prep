/*
 * Problem : The Skyline Problem (LeetCode 218)
 * Link    : https://leetcode.com/problems/the-skyline-problem/
 * Pattern : Sweep line + multiset (max of active heights)
 * Level   : Hard
 *
 * Task    : Given rectangular buildings [left, right, height] on a common ground, output the
 *           outline as the list of x positions where the visible height changes, with the new height.
 * Idea    : The outline can only change at building edges, and at any x the visible height is
 *           the maximum height among buildings covering x. Sweep the edges left to right while
 *           keeping the active heights in a multiset (O(log n) insert, erase one copy, read max);
 *           emit a key point whenever the max changes. Encoding starts as (x, -h) and ends as
 *           (x, h) and sorting makes ties safe: at the same x, starts come before ends and taller
 *           starts first, so no spurious dip or duplicate point appears.
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: Adjacent buildings of equal height must not produce a point between them; erase a
 *           single copy (hs.find), not every copy of that height; ground height 0 stays in the set.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<pair<int, int>> events;
        for (auto& b : buildings) {
            events.push_back({b[0], -b[2]});  // start: negative so it sorts first
            events.push_back({b[1], b[2]});   // end
        }
        sort(events.begin(), events.end());
        multiset<int> heights{0};
        vector<vector<int>> res;
        int prevH = 0;
        for (auto& [x, h] : events) {
            if (h < 0) heights.insert(-h);
            else heights.erase(heights.find(h));
            int cur = *heights.rbegin();
            if (cur != prevH) {
                res.push_back({x, cur});
                prevH = cur;
            }
        }
        return res;
    }
};

int main() {
    Solution s;
    {
        vector<vector<int>> b{{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};
        assert((s.getSkyline(b) ==
                vector<vector<int>>{{2, 10}, {3, 15}, {7, 12}, {12, 0}, {15, 10}, {20, 8}, {24, 0}}));
    }
    {   // adjacent equal heights merge
        vector<vector<int>> b{{0, 2, 3}, {2, 5, 3}};
        assert((s.getSkyline(b) == vector<vector<int>>{{0, 3}, {5, 0}}));
    }
    {   // edge: single building
        vector<vector<int>> b{{1, 2, 1}};
        assert((s.getSkyline(b) == vector<vector<int>>{{1, 1}, {2, 0}}));
    }
    {   // same start, different heights; a building hidden inside another
        vector<vector<int>> b{{1, 5, 3}, {1, 5, 7}, {2, 3, 4}};
        assert((s.getSkyline(b) == vector<vector<int>>{{1, 7}, {5, 0}}));
    }
    {   // tall building ends where a short one starts
        vector<vector<int>> b{{0, 5, 10}, {5, 8, 4}};
        assert((s.getSkyline(b) == vector<vector<int>>{{0, 10}, {5, 4}, {8, 0}}));
    }
    cout << "0218-the-skyline-problem: OK\n";
}
