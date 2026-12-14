/*
 * Problem : Median of Two Sorted Arrays (LeetCode 4)
 * Link    : https://leetcode.com/problems/median-of-two-sorted-arrays/
 * Pattern : Binary Search (on a partition)
 * Level   : Hard
 *
 * Task    : Two sorted arrays are given; return the median of all their values together in
 *           O(log(min(m, n))).
 * Idea    : Merging is O(m + n). Instead, choose how many elements i to take from the smaller array A
 *           for the "left half" of the merged order; then j = half - i come from B. The split is right
 *           exactly when A[i-1] <= B[j] and B[j-1] <= A[i] (everything on the left is <= everything on
 *           the right). If A[i-1] > B[j], we took too many from A, so move i left; otherwise move it
 *           right. That condition is monotonic in i, so binary search finds the split. The median is
 *           then the max of the left side (odd total) or the average of max-left and min-right (even).
 * Time    : O(log(min(m, n)))      Space : O(1)
 * Pitfalls: Search the SMALLER array so j stays in [0, n]; sentinels INT_MIN / INT_MAX at the edges;
 *           one array empty; averaging two ints can overflow (convert to double first).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);
        const vector<int>& a = nums1;
        const vector<int>& b = nums2;
        int m = a.size(), n = b.size();
        int half = (m + n + 1) / 2;  // size of the left half (gets the extra element when odd)
        int lo = 0, hi = m;
        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;  // elements taken from a
            int j = half - i;            // elements taken from b
            int aLeft = (i == 0) ? INT_MIN : a[i - 1];
            int aRight = (i == m) ? INT_MAX : a[i];
            int bLeft = (j == 0) ? INT_MIN : b[j - 1];
            int bRight = (j == n) ? INT_MAX : b[j];
            if (aLeft <= bRight && bLeft <= aRight) {
                if ((m + n) % 2 == 1) return max(aLeft, bLeft);
                return ((double)max(aLeft, bLeft) + (double)min(aRight, bRight)) / 2.0;
            }
            if (aLeft > bRight) hi = i - 1;  // took too many from a
            else lo = i + 1;                 // took too few from a
        }
        return 0.0;  // unreachable for valid input
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 3}, b{2}; assert(s.findMedianSortedArrays(a, b) == 2.0); }
    { vector<int> a{1, 2}, b{3, 4}; assert(s.findMedianSortedArrays(a, b) == 2.5); }
    { vector<int> a{}, b{1}; assert(s.findMedianSortedArrays(a, b) == 1.0); }          // edge: one empty
    { vector<int> a{2, 3}, b{}; assert(s.findMedianSortedArrays(a, b) == 2.5); }
    { vector<int> a{0, 0}, b{0, 0}; assert(s.findMedianSortedArrays(a, b) == 0.0); }
    { vector<int> a{1, 2, 3, 4, 5}, b{6}; assert(s.findMedianSortedArrays(a, b) == 3.5); }
    { vector<int> a{INT_MAX}, b{INT_MAX}; assert(s.findMedianSortedArrays(a, b) == (double)INT_MAX); }  // no overflow
    cout << "0004-median-of-two-sorted-arrays: OK\n";
}
