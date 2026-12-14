/*
 * Problem : Find Minimum in Rotated Sorted Array (LeetCode 153)
 * Link    : https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
 * Pattern : Binary Search (on a property, not a value)
 * Level   : Medium
 *
 * Task    : A sorted array of distinct values was rotated by an unknown amount; return its smallest
 *           value in O(log n).
 * Idea    : Compare the middle with the LAST element. Every value in the left (higher) run is greater
 *           than the last element; every value in the right run, which begins with the minimum, is
 *           <= the last element. So "nums[i] <= nums.back()" is F F F T T T and the minimum is the first
 *           T. If nums[mid] > nums[hi], the minimum is strictly right of mid; otherwise it is mid or left.
 * Time    : O(log n)      Space : O(1)
 * Pitfalls: Comparing with nums[lo] instead fails on an unrotated array; not rotated at all; n = 1 or 2;
 *           with duplicates (LC 154) the worst case becomes O(n) (shrink hi by one on equality).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;  // mid is in the higher left run
            else hi = mid;                           // mid is in the run that starts with the minimum
        }
        return nums[lo];
    }
};

int main() {
    Solution s;
    { vector<int> a{3, 4, 5, 1, 2}; assert(s.findMin(a) == 1); }
    { vector<int> a{4, 5, 6, 7, 0, 1, 2}; assert(s.findMin(a) == 0); }
    { vector<int> a{11, 13, 15, 17}; assert(s.findMin(a) == 11); }     // not rotated
    { vector<int> a{7}; assert(s.findMin(a) == 7); }                   // edge: one element
    { vector<int> a{2, 1}; assert(s.findMin(a) == 1); }
    { vector<int> a{2, 3, 4, 5, 1}; assert(s.findMin(a) == 1); }       // minimum at the end
    cout << "0153-find-minimum-in-rotated-sorted-array: OK\n";
}
