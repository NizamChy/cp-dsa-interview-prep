/*
 * Problem : Trapping Rain Water (LeetCode 42)
 * Link    : https://leetcode.com/problems/trapping-rain-water/
 * Pattern : Two Pointers (opposite ends with running maxima)
 * Level   : Hard
 *
 * Task    : Bars of width 1 have the given heights; compute how many unit cells of water stay
 *           trapped between them after rain.
 * Idea    : Water above bar i = min(tallest bar on its left, tallest on its right) - h[i]. Prefix and
 *           suffix max arrays give O(n) time and O(n) space; a monotonic stack also works. Two pointers
 *           drop the arrays: keep leftMax and rightMax. If leftMax < rightMax, then for bar l the
 *           right side certainly has something at least rightMax > leftMax, so its level is decided
 *           by leftMax alone: add leftMax - h[l] and move l. Otherwise the same argument settles r.
 *           We always process the side whose limiting wall is already known.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Fewer than 3 bars trap nothing; flat or strictly monotonic terrain traps nothing;
 *           update the max before adding so the difference is never negative.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1;
        int leftMax = 0, rightMax = 0, water = 0;
        while (l < r) {
            leftMax = max(leftMax, height[l]);
            rightMax = max(rightMax, height[r]);
            if (leftMax < rightMax) {
                water += leftMax - height[l];
                l++;
            } else {
                water += rightMax - height[r];
                r--;
            }
        }
        return water;
    }
};

int main() {
    Solution s;
    { vector<int> h{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}; assert(s.trap(h) == 6); }
    { vector<int> h{4, 2, 0, 3, 2, 5}; assert(s.trap(h) == 9); }
    { vector<int> h{}; assert(s.trap(h) == 0); }                  // edge: empty
    { vector<int> h{1, 2, 3, 4}; assert(s.trap(h) == 0); }        // monotonic: nothing trapped
    { vector<int> h{3, 0, 3}; assert(s.trap(h) == 3); }
    cout << "0042-trapping-rain-water: OK\n";
}
