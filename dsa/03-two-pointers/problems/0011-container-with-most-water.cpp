/*
 * Problem : Container With Most Water (LeetCode 11)
 * Link    : https://leetcode.com/problems/container-with-most-water/
 * Pattern : Two Pointers (opposite ends, greedy discard)
 * Level   : Medium
 *
 * Task    : Vertical walls stand at every index with the given heights; pick two walls that, with the
 *           x-axis, hold the most water (width times the shorter wall).
 * Idea    : Brute force checks all O(n^2) pairs. Start with the widest pair (0, n-1) and always move the
 *           SHORTER wall inward. Why that is safe: the shorter wall h[l] limits every container that
 *           uses it, and any other partner for it lies closer, so its width only shrinks while its
 *           height stays capped at h[l]. Every remaining pair with l is therefore no better than the
 *           one just measured, so l can be thrown away without losing the optimum.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Moving the taller wall instead (can skip the answer); equal heights (moving either is
 *           fine); area can need long long if heights and n were larger.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1, best = 0;
        while (l < r) {
            best = max(best, (r - l) * min(height[l], height[r]));
            if (height[l] < height[r]) l++;
            else r--;
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> h{1, 8, 6, 2, 5, 4, 8, 3, 7}; assert(s.maxArea(h) == 49); }
    { vector<int> h{1, 1}; assert(s.maxArea(h) == 1); }               // edge: two walls
    { vector<int> h{4, 3, 2, 1, 4}; assert(s.maxArea(h) == 16); }     // outermost pair wins
    { vector<int> h{1, 2, 1}; assert(s.maxArea(h) == 2); }
    { vector<int> h{0, 0, 0}; assert(s.maxArea(h) == 0); }
    cout << "0011-container-with-most-water: OK\n";
}
