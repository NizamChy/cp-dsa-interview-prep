/*
 * Problem : Maximum Product Subarray (LeetCode 152)
 * Link    : https://leetcode.com/problems/maximum-product-subarray/
 * Pattern : Dynamic Programming (1D) / Kadane variant
 * Level   : Medium
 *
 * Task    : Find the largest product of any non-empty contiguous run of the array.
 * Idea    : Kadane, but track both the max AND min product ending at i: a negative number turns the most
 *           negative product into the most positive one. At each x the new max/min are among
 *           {x, x*maxPrev, x*minPrev}. Brute force over all subarrays is O(n^2).
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Update max and min from the OLD values (save before overwriting). Zero resets both
 *           (handled since x itself is a candidate). All-negative single element [-2] -> -2, not 0.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int hi = nums[0], lo = nums[0], best = nums[0];
        for (size_t i = 1; i < nums.size(); ++i) {
            int x = nums[i];
            int a = x * hi, b = x * lo;
            hi = max({x, a, b});
            lo = min({x, a, b});
            best = max(best, hi);
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 3, -2, 4}; assert(s.maxProduct(a) == 6); }
    { vector<int> a{-2, 0, -1}; assert(s.maxProduct(a) == 0); }
    { vector<int> a{-2}; assert(s.maxProduct(a) == -2); }          // edge: single negative
    { vector<int> a{-2, 3, -4}; assert(s.maxProduct(a) == 24); }   // two negatives cancel
    { vector<int> a{0, 2}; assert(s.maxProduct(a) == 2); }
    cout << "0152-maximum-product-subarray: OK\n";
}
