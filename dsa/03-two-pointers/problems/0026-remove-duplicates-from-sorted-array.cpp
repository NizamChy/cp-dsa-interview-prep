/*
 * Problem : Remove Duplicates from Sorted Array (LeetCode 26)
 * Link    : https://leetcode.com/problems/remove-duplicates-from-sorted-array/
 * Pattern : Two Pointers (slow writer / fast reader)
 * Level   : Easy
 *
 * Task    : In a non-decreasing array, keep one copy of each value at the front, in order, and return
 *           how many distinct values there are. Work in place.
 * Idea    : A set would need extra memory. Use a fast pointer that reads every element and a slow
 *           pointer that marks where the next kept value goes. Because the array is sorted, a value
 *           is new exactly when it differs from the last value written, so one comparison decides.
 *           The prefix [0, write) is always the deduplicated version of what has been read.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Empty array; comparing with nums[i-1] instead of nums[write-1] also works here but not for
 *           the "keep at most two copies" follow-up (LC 80), where you compare with nums[write-2].
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int write = 0;
        for (int x : nums)
            if (write == 0 || x != nums[write - 1]) nums[write++] = x;
        return write;
    }
};

int main() {
    Solution s;
    {
        vector<int> a{1, 1, 2};
        int k = s.removeDuplicates(a);
        assert(k == 2 && (vector<int>(a.begin(), a.begin() + k) == vector<int>{1, 2}));
    }
    {
        vector<int> a{0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
        int k = s.removeDuplicates(a);
        assert(k == 5 && (vector<int>(a.begin(), a.begin() + k) == vector<int>{0, 1, 2, 3, 4}));
    }
    { vector<int> a{}; assert(s.removeDuplicates(a) == 0); }                       // edge: empty
    { vector<int> a{7, 7, 7}; assert(s.removeDuplicates(a) == 1 && a[0] == 7); }
    { vector<int> a{-3, -1, 0, 2}; assert(s.removeDuplicates(a) == 4); }           // already distinct
    cout << "0026-remove-duplicates-from-sorted-array: OK\n";
}
