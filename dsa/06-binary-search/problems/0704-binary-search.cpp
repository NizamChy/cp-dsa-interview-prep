/*
 * Problem : Binary Search (LeetCode 704)
 * Link    : https://leetcode.com/problems/binary-search/
 * Pattern : Binary Search (classic, on a sorted array)
 * Level   : Easy
 *
 * Task    : Return the position of target in a strictly increasing array, or -1 if it is absent,
 *           in O(log n).
 * Idea    : A linear scan is O(n). Because the array is sorted, comparing target with the middle
 *           element tells us which half CANNOT contain it, so we discard half each step. Invariant:
 *           if target is present, it lies in [lo, hi]. The loop ends when the range is empty.
 *           Here written in the lower_bound style: find the first index with nums[i] >= target, then
 *           check whether it equals target.
 * Time    : O(log n)      Space : O(1)
 * Pitfalls: (lo + hi) / 2 overflow (use lo + (hi - lo) / 2); infinite loops when lo = mid with a
 *           closed range; off-by-one between [lo, hi] and [lo, hi) conventions; target outside range.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = nums.size();            // answer (first index with nums[i] >= target) in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;  // mid and everything left of it are too small
            else hi = mid;                         // mid might be the answer
        }
        return (lo < (int)nums.size() && nums[lo] == target) ? lo : -1;
    }
};

int main() {
    Solution s;
    { vector<int> a{-1, 0, 3, 5, 9, 12}; assert(s.search(a, 9) == 4); }
    { vector<int> a{-1, 0, 3, 5, 9, 12}; assert(s.search(a, 2) == -1); }
    { vector<int> a{5}; assert(s.search(a, 5) == 0); }                     // edge: one element
    { vector<int> a{5}; assert(s.search(a, -5) == -1); }
    { vector<int> a{1, 3, 5, 7}; assert(s.search(a, 8) == -1); }           // past the end
    { vector<int> a{1, 3, 5, 7}; assert(s.search(a, 1) == 0 && s.search(a, 7) == 3); }
    cout << "0704-binary-search: OK\n";
}
