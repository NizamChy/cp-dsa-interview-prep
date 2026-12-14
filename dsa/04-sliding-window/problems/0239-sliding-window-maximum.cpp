/*
 * Problem : Sliding Window Maximum (LeetCode 239)
 * Link    : https://leetcode.com/problems/sliding-window-maximum/
 * Pattern : Sliding Window + Monotonic Deque
 * Level   : Hard
 *
 * Task    : For every window of k consecutive elements, report its largest value.
 * Idea    : Rescanning each window is O(n*k); a multiset or heap gives O(n log k). A deque of indices
 *           whose values strictly decrease from front to back does it in O(n). When a new value
 *           arrives, every smaller value at the back is popped: it is older AND smaller, so it can
 *           never be the maximum of any future window. The front is the current maximum; drop it
 *           once it slides out of the window. Each index is pushed and popped at most once.
 * Time    : O(n)      Space : O(k)
 * Pitfalls: Store indices, not values (needed to know when the front expires); k = 1 returns the
 *           input; equal values (popping with <= or < both work, but be consistent).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;  // indices, values decreasing from front to back
        vector<int> result;
        for (int i = 0; i < (int)nums.size(); i++) {
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();       // front left the window
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();  // dominated values
            dq.push_back(i);
            if (i >= k - 1) result.push_back(nums[dq.front()]);
        }
        return result;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 3, -1, -3, 5, 3, 6, 7}; assert((s.maxSlidingWindow(a, 3) == vector<int>{3, 3, 5, 5, 6, 7})); }
    { vector<int> a{1}; assert((s.maxSlidingWindow(a, 1) == vector<int>{1})); }              // edge
    { vector<int> a{9, 8, 7}; assert((s.maxSlidingWindow(a, 2) == vector<int>{9, 8})); }      // decreasing
    { vector<int> a{1, -1}; assert((s.maxSlidingWindow(a, 1) == vector<int>{1, -1})); }       // k = 1
    { vector<int> a{4, 4, 4, 2}; assert((s.maxSlidingWindow(a, 4) == vector<int>{4})); }      // k = n
    cout << "0239-sliding-window-maximum: OK\n";
}
