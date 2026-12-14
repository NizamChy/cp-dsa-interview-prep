/*
 * Problem : Next Greater Element I (LeetCode 496)
 * Link    : https://leetcode.com/problems/next-greater-element-i/
 * Pattern : Monotonic Stack + hash map
 * Level   : Easy
 *
 * Task    : nums2 has distinct values and nums1 is a subset of it. For each value of nums1, find the
 *           first larger value to its right in nums2, or -1.
 * Idea    : Searching right for each query is O(|nums1| * |nums2|). Instead compute the next greater
 *           value for EVERY element of nums2 in one pass with a decreasing stack: when x arrives, it is
 *           the answer for every smaller value on top of the stack (they were waiting and x is the first
 *           larger one to their right). Store answers in a hash map, then look up each query.
 * Time    : O(|nums1| + |nums2|)      Space : O(|nums2|)
 * Pitfalls: Values never popped have no greater element (-1); the map is keyed by value, which works
 *           only because values are distinct (otherwise key by index).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> nextGreater;
        vector<int> st;  // values, decreasing from bottom to top
        for (int x : nums2) {
            while (!st.empty() && st.back() < x) {
                nextGreater[st.back()] = x;
                st.pop_back();
            }
            st.push_back(x);
        }
        vector<int> result;
        result.reserve(nums1.size());
        for (int q : nums1) {
            auto it = nextGreater.find(q);
            result.push_back(it == nextGreater.end() ? -1 : it->second);
        }
        return result;
    }
};

int main() {
    Solution s;
    { vector<int> a{4, 1, 2}, b{1, 3, 4, 2}; assert((s.nextGreaterElement(a, b) == vector<int>{-1, 3, -1})); }
    { vector<int> a{2, 4}, b{1, 2, 3, 4}; assert((s.nextGreaterElement(a, b) == vector<int>{3, -1})); }
    { vector<int> a{1}, b{1}; assert((s.nextGreaterElement(a, b) == vector<int>{-1})); }                // edge
    { vector<int> a{5, 3, 1}, b{5, 3, 1, 6}; assert((s.nextGreaterElement(a, b) == vector<int>{6, 6, 6})); }
    cout << "0496-next-greater-element-i: OK\n";
}
