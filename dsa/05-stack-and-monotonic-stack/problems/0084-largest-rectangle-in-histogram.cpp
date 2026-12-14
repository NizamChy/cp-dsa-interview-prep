/*
 * Problem : Largest Rectangle in Histogram (LeetCode 84)
 * Link    : https://leetcode.com/problems/largest-rectangle-in-histogram/
 * Pattern : Monotonic Stack (previous / next smaller element)
 * Level   : Hard
 *
 * Task    : Bars of width 1 stand side by side; find the area of the largest axis-aligned rectangle
 *           that fits entirely inside the bars.
 * Idea    : The best rectangle has the height of some bar i and stretches left and right until a
 *           shorter bar blocks it. So for each bar we need its nearest shorter bar on each side;
 *           trying all spans is O(n^2). Keep a stack of indices with increasing heights. When bar i
 *           is not taller than the top, the top bar has found its right limit (i), and its left limit
 *           is the new top after popping (the nearest shorter bar on the left). Compute its area then.
 *           A height-0 sentinel at the end flushes everything. Each bar is pushed/popped once.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Forgetting to flush the stack at the end (sentinel); width when the stack becomes empty is
 *           i (the bar extends to index 0); equal heights (popping on >= is fine: the last equal bar
 *           still computes the full width); area can overflow int for larger limits.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        vector<int> st;  // indices with increasing heights
        long long best = 0;
        for (int i = 0; i <= n; i++) {
            int h = (i == n) ? 0 : heights[i];  // sentinel flushes the stack
            while (!st.empty() && heights[st.back()] >= h) {
                int height = heights[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();  // nearest shorter bar on the left
                best = max(best, (long long)height * (i - left - 1));
            }
            st.push_back(i);
        }
        return (int)best;
    }
};

int main() {
    Solution s;
    { vector<int> h{2, 1, 5, 6, 2, 3}; assert(s.largestRectangleArea(h) == 10); }
    { vector<int> h{2, 4}; assert(s.largestRectangleArea(h) == 4); }
    { vector<int> h{1}; assert(s.largestRectangleArea(h) == 1); }                 // edge: one bar
    { vector<int> h{2, 2, 2}; assert(s.largestRectangleArea(h) == 6); }           // equal heights
    { vector<int> h{6, 2, 5, 4, 5, 1, 6}; assert(s.largestRectangleArea(h) == 12); }
    { vector<int> h{0, 0}; assert(s.largestRectangleArea(h) == 0); }
    cout << "0084-largest-rectangle-in-histogram: OK\n";
}
