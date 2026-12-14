/*
 * Problem : Merge Sorted Array (LeetCode 88)
 * Link    : https://leetcode.com/problems/merge-sorted-array/
 * Pattern : Two Pointers (fill from the back)
 * Level   : Easy
 *
 * Task    : nums1 has m sorted values followed by n spare slots; nums2 has n sorted values. Merge
 *           nums2 into nums1 so that all m + n values end up sorted inside nums1.
 * Idea    : Merging from the front would overwrite nums1 values not yet used (or needs an O(m) copy).
 *           Merge from the BACK instead: repeatedly put the larger of the two current tails into the
 *           last free slot. Why nothing is overwritten: the write position k = i + j + 1 is always
 *           strictly to the right of i while nums2 still has items, so it only lands on a slot that is
 *           spare or already consumed.
 * Time    : O(m + n)      Space : O(1)
 * Pitfalls: m = 0 (copy all of nums2); n = 0 (nothing to do); once nums2 is exhausted the rest of
 *           nums1 is already in place, so loop on j >= 0 only.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int i = m - 1, j = n - 1, k = m + n - 1;
        while (j >= 0) {
            if (i >= 0 && nums1[i] > nums2[j]) nums1[k--] = nums1[i--];
            else nums1[k--] = nums2[j--];
        }
    }
};

int main() {
    Solution s;
    {
        vector<int> a{1, 2, 3, 0, 0, 0}, b{2, 5, 6};
        s.merge(a, 3, b, 3);
        assert((a == vector<int>{1, 2, 2, 3, 5, 6}));
    }
    { vector<int> a{1}, b{}; s.merge(a, 1, b, 0); assert((a == vector<int>{1})); }        // n = 0
    { vector<int> a{0}, b{1}; s.merge(a, 0, b, 1); assert((a == vector<int>{1})); }       // edge: m = 0
    {
        vector<int> a{4, 5, 6, 0, 0, 0}, b{1, 2, 3};                                      // all of b first
        s.merge(a, 3, b, 3);
        assert((a == vector<int>{1, 2, 3, 4, 5, 6}));
    }
    cout << "0088-merge-sorted-array: OK\n";
}
