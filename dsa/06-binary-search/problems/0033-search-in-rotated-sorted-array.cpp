/*
 * Problem : Search in Rotated Sorted Array (LeetCode 33)
 * Link    : https://leetcode.com/problems/search-in-rotated-sorted-array/
 * Pattern : Binary Search (decide which half is sorted)
 * Level   : Medium
 *
 * Task    : A sorted array of distinct values was rotated at an unknown pivot; find the index of target
 *           (or -1) in O(log n).
 * Idea    : Linear scan is O(n). Cut at mid: at least one of the two halves [lo, mid] or [mid, hi] is
 *           fully sorted (the rotation break can be in only one of them). Detect which one by comparing
 *           nums[lo] with nums[mid]. For the sorted half, a simple range check tells whether target can
 *           be inside it; if yes search there, otherwise target can only be in the other half. Each step
 *           still halves the range. (Alternative: find the pivot with LC 153, then search one side.)
 * Time    : O(log n)      Space : O(1)
 * Pitfalls: Use <= in nums[lo] <= nums[mid] (when lo == mid the left half is one element and sorted);
 *           strict vs non-strict ends in the range checks; with duplicates (LC 81) this breaks.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                          // left half [lo, mid] is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                                              // right half [mid, hi] is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
    }
};

int main() {
    Solution s;
    { vector<int> a{4, 5, 6, 7, 0, 1, 2}; assert(s.search(a, 0) == 4); }
    { vector<int> a{4, 5, 6, 7, 0, 1, 2}; assert(s.search(a, 3) == -1); }
    { vector<int> a{1}; assert(s.search(a, 0) == -1 && s.search(a, 1) == 0); }   // edge: one element
    { vector<int> a{3, 1}; assert(s.search(a, 1) == 1); }
    { vector<int> a{5, 1, 3}; assert(s.search(a, 5) == 0 && s.search(a, 3) == 2); }
    { vector<int> a{1, 2, 3, 4, 5}; assert(s.search(a, 4) == 3); }               // not rotated
    cout << "0033-search-in-rotated-sorted-array: OK\n";
}
