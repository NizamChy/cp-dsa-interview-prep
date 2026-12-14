/*
 * Problem : Range Sum Query - Immutable (LeetCode 303)
 * Link    : https://leetcode.com/problems/range-sum-query-immutable/
 * Pattern : Prefix sums
 * Level   : Easy
 *
 * Task    : Preprocess a fixed array so that the sum of any inclusive index range can be answered
 *           quickly, many times.
 * Idea    : Summing each range is O(n) per query. Store pre[i] = nums[0] + ... + nums[i-1];
 *           then sum(l..r) = pre[r+1] - pre[l], because both prefixes share nums[0..l-1], which
 *           cancels. The extra leading 0 removes the l = 0 special case.
 * Time    : O(n) build, O(1) per query      Space : O(n)
 * Pitfalls: Off-by-one between inclusive r and the shifted prefix array; overflow for large sums
 *           (use long long in general).
 */
#include <bits/stdc++.h>
using namespace std;

class NumArray {
    vector<long long> pre;
public:
    NumArray(vector<int>& nums) : pre(nums.size() + 1, 0) {
        for (size_t i = 0; i < nums.size(); ++i) pre[i + 1] = pre[i] + nums[i];
    }
    int sumRange(int left, int right) { return static_cast<int>(pre[right + 1] - pre[left]); }
};

int main() {
    {
        vector<int> a{-2, 0, 3, -5, 2, -1};
        NumArray na(a);
        assert(na.sumRange(0, 2) == 1);
        assert(na.sumRange(2, 5) == -1);
        assert(na.sumRange(0, 5) == -3);
        assert(na.sumRange(3, 3) == -5);  // edge: single element
    }
    {
        vector<int> a{7};
        NumArray na(a);
        assert(na.sumRange(0, 0) == 7);   // edge: one-element array
    }
    cout << "0303-range-sum-query-immutable: OK\n";
}
