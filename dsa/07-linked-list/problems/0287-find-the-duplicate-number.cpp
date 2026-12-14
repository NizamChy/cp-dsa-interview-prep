/*
 * Problem : Find the Duplicate Number (LeetCode 287)
 * Link    : https://leetcode.com/problems/find-the-duplicate-number/
 * Pattern : Linked List idea on an array (Floyd's cycle detection)
 * Level   : Medium
 *
 * Task    : An array of n + 1 integers holds values in [1, n], so some value repeats (possibly many
 *           times). Find it without modifying the array and with O(1) extra space.
 * Idea    : Sorting modifies the array; a hash set uses O(n) space. View index i as a node with an edge
 *           i -> nums[i]. Every value is in [1, n], so starting from 0 we never leave the array and must
 *           eventually loop. Index 0 has no incoming edge (no value is 0), and the duplicate value d has
 *           two incoming edges, so d is exactly where the path from 0 enters the cycle. Floyd finds that
 *           entry: (1) slow/fast meet somewhere inside the cycle; (2) restart one pointer at 0 and move
 *           both one step at a time; they meet at the entry. Why (2) works: if the tail has length a and
 *           the meeting point is b steps into a cycle of length c, then 2(a + b) = a + b + kc, so
 *           a = kc - b: walking a steps from the meeting point also lands on the entry.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Phase 1 must start both at 0 and step before comparing; the duplicate may appear more than
 *           twice; binary search on the value (count <= mid) is the O(n log n) alternative.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow = 0, fast = 0;
        do {                                   // phase 1: meet inside the cycle
            slow = nums[slow];
            fast = nums[nums[fast]];
        } while (slow != fast);
        slow = 0;                              // phase 2: find the cycle entry
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 3, 4, 2, 2}; assert(s.findDuplicate(a) == 2); }
    { vector<int> a{3, 1, 3, 4, 2}; assert(s.findDuplicate(a) == 3); }
    { vector<int> a{3, 3, 3, 3, 3}; assert(s.findDuplicate(a) == 3); }     // repeated many times
    { vector<int> a{1, 1}; assert(s.findDuplicate(a) == 1); }              // edge: smallest input
    { vector<int> a{2, 5, 9, 6, 9, 3, 8, 9, 7, 1}; assert(s.findDuplicate(a) == 9); }
    cout << "0287-find-the-duplicate-number: OK\n";
}
