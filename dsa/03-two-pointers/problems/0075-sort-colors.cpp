/*
 * Problem : Sort Colors (LeetCode 75)
 * Link    : https://leetcode.com/problems/sort-colors/
 * Pattern : Two Pointers (three-way partition, Dutch national flag)
 * Level   : Medium
 *
 * Task    : An array holds only 0s, 1s and 2s; rearrange it in place so all 0s come first, then 1s,
 *           then 2s, in one pass without a library sort.
 * Idea    : Counting sort takes two passes. Dijkstra's Dutch-flag partition keeps three regions:
 *           [0, low) are 0s, [low, mid) are 1s, (high, n-1] are 2s, and [mid, high] is unknown.
 *           Look at a[mid]: a 0 is swapped to low (both advance), a 1 just advances mid, a 2 is
 *           swapped to high and high shrinks, but mid stays because the value swapped in is still
 *           unexamined. Why it works: each step keeps the invariant and shrinks the unknown region
 *           by one, so when it is empty the array is sorted.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Advancing mid after swapping with high (skips an unexamined value); loop condition must
 *           be mid <= high; high can go to -1 when it is an int, which is fine, but not as size_t.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int low = 0, mid = 0, high = (int)nums.size() - 1;
        while (mid <= high) {
            if (nums[mid] == 0) std::swap(nums[low++], nums[mid++]);
            else if (nums[mid] == 1) mid++;
            else std::swap(nums[mid], nums[high--]);
        }
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 0, 2, 1, 1, 0}; s.sortColors(a); assert((a == vector<int>{0, 0, 1, 1, 2, 2})); }
    { vector<int> a{2, 0, 1}; s.sortColors(a); assert((a == vector<int>{0, 1, 2})); }
    { vector<int> a{0}; s.sortColors(a); assert((a == vector<int>{0})); }                   // edge: one item
    { vector<int> a{2, 2, 2, 0}; s.sortColors(a); assert((a == vector<int>{0, 2, 2, 2})); }
    { vector<int> a{1, 2, 0, 1, 2, 0, 1}; s.sortColors(a); assert((a == vector<int>{0, 0, 1, 1, 1, 2, 2})); }
    cout << "0075-sort-colors: OK\n";
}
