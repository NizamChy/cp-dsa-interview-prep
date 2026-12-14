/*
 * Problem : Find First and Last Position of Element in Sorted Array (LeetCode 34)
 * Link    : https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
 * Pattern : Binary Search (lower_bound / upper_bound)
 * Level   : Medium
 *
 * Task    : In a non-decreasing array, return the first and last index holding target, or [-1, -1],
 *           in O(log n).
 * Idea    : Finding one copy and then walking outwards is O(n) when the value repeats a lot. Instead run
 *           two boundary searches: first = first index with value >= target (lower_bound), and
 *           last = (first index with value > target) - 1 (upper_bound - 1). Both predicates are
 *           monotonic (F...F T...T), so each search is a plain "first true" binary search.
 * Time    : O(log n)      Space : O(1)
 * Pitfalls: Target absent (first == n, or nums[first] != target); empty array; all elements equal.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    // First index i in [0, n] with nums[i] >= target (strict = false) or nums[i] > target (strict = true).
    int firstAtLeast(const vector<int>& nums, int target, bool strict) {
        int lo = 0, hi = nums.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            bool goesRight = strict ? nums[mid] <= target : nums[mid] < target;
            if (goesRight) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = firstAtLeast(nums, target, false);
        if (first == (int)nums.size() || nums[first] != target) return {-1, -1};
        int last = firstAtLeast(nums, target, true) - 1;
        return {first, last};
    }
};

int main() {
    Solution s;
    { vector<int> a{5, 7, 7, 8, 8, 10}; assert((s.searchRange(a, 8) == vector<int>{3, 4})); }
    { vector<int> a{5, 7, 7, 8, 8, 10}; assert((s.searchRange(a, 6) == vector<int>{-1, -1})); }
    { vector<int> a{}; assert((s.searchRange(a, 0) == vector<int>{-1, -1})); }          // edge: empty
    { vector<int> a{1}; assert((s.searchRange(a, 1) == vector<int>{0, 0})); }
    { vector<int> a{2, 2, 2}; assert((s.searchRange(a, 2) == vector<int>{0, 2})); }     // all equal
    { vector<int> a{1, 3}; assert((s.searchRange(a, 4) == vector<int>{-1, -1})); }      // past the end
    cout << "0034-find-first-and-last-position-of-element-in-sorted-array: OK\n";
}
