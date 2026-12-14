/*
 * Problem : Product of Array Except Self (LeetCode 238)
 * Link    : https://leetcode.com/problems/product-of-array-except-self/
 * Pattern : Arrays & Hashing (prefix / suffix products)
 * Level   : Medium
 *
 * Task    : For every index, output the product of all the other elements, without using division.
 * Idea    : Brute force multiplies n-1 values per index, O(n^2). Division breaks on zeros and is
 *           forbidden. answer[i] = (product of everything left of i) * (product of everything right
 *           of i). Fill the left products into the output, then sweep from the right with one
 *           running variable, so the only extra memory is the output itself.
 * Time    : O(n)      Space : O(1) extra (output array not counted)
 * Pitfalls: One zero (only that index is non-zero) and two zeros (all zero) fall out naturally;
 *           negative values; n = 2.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> answer(n, 1);
        for (int i = 1; i < n; i++) answer[i] = answer[i - 1] * nums[i - 1];  // prefix products
        int suffix = 1;
        for (int i = n - 1; i >= 0; i--) {
            answer[i] *= suffix;
            suffix *= nums[i];
        }
        return answer;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 2, 3, 4}; assert((s.productExceptSelf(a) == vector<int>{24, 12, 8, 6})); }
    { vector<int> a{-1, 1, 0, -3, 3}; assert((s.productExceptSelf(a) == vector<int>{0, 0, 9, 0, 0})); }
    { vector<int> a{0, 0, 5}; assert((s.productExceptSelf(a) == vector<int>{0, 0, 0})); }  // two zeros
    { vector<int> a{2, -3}; assert((s.productExceptSelf(a) == vector<int>{-3, 2})); }      // n = 2
    cout << "0238-product-of-array-except-self: OK\n";
}
