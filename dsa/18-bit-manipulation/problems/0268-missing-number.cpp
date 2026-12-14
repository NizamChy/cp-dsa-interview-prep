/*
 * Problem : Missing Number (LeetCode 268)
 * Link    : https://leetcode.com/problems/missing-number/
 * Pattern : Bit Manipulation (XOR) / Math
 * Level   : Easy
 *
 * Task    : An array holds n distinct numbers taken from 0..n, so exactly one value of that
 *           range is absent; find it.
 * Idea    : Sorting is O(n log n) and a set is O(n) memory. XOR every index 0..n with every
 *           value: each present number cancels with its index, leaving the absent one. The sum
 *           formula n(n+1)/2 - sum also works but can overflow for large n; XOR cannot.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Missing value may be 0 or n; remember to fold in n itself (indices stop at n-1).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        int acc = n;  // index n has no slot in the loop
        for (int i = 0; i < n; ++i) acc ^= i ^ nums[i];
        return acc;
    }
};

int main() {
    Solution s;
    { vector<int> a{3, 0, 1}; assert(s.missingNumber(a) == 2); }
    { vector<int> a{0, 1}; assert(s.missingNumber(a) == 2); }                       // missing n
    { vector<int> a{9, 6, 4, 2, 3, 5, 7, 0, 1}; assert(s.missingNumber(a) == 8); }
    { vector<int> a{1}; assert(s.missingNumber(a) == 0); }                          // missing 0
    cout << "0268-missing-number: OK\n";
}
