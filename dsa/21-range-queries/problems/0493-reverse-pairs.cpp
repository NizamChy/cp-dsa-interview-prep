/*
 * Problem : Reverse Pairs (LeetCode 493)
 * Link    : https://leetcode.com/problems/reverse-pairs/
 * Pattern : Divide and conquer (merge sort counting) / Fenwick tree
 * Level   : Hard
 *
 * Task    : Count index pairs i < j with nums[i] > 2 * nums[j].
 * Idea    : Checking every pair is O(n^2). In merge sort, every pair (i, j) is split exactly once:
 *           i in the left half, j in the right half. When both halves are already sorted, the
 *           set of right elements with 2 * right < left[i] is a prefix of the right half, and
 *           that prefix only grows as left[i] grows - so one forward-moving pointer counts all
 *           pairs for this split in linear time. Then merge as usual.
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: 2 * nums[j] overflows int (use 2LL); count before merging (the condition is not the
 *           merge order); duplicates and negatives.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    long long sortCount(vector<int>& a, vector<int>& tmp, int lo, int hi) {  // [lo, hi)
        if (hi - lo <= 1) return 0;
        int mid = lo + (hi - lo) / 2;
        long long pairs = sortCount(a, tmp, lo, mid) + sortCount(a, tmp, mid, hi);
        int j = mid;
        for (int i = lo; i < mid; ++i) {
            while (j < hi && (long long)a[i] > 2LL * a[j]) ++j;
            pairs += j - mid;
        }
        merge(a.begin() + lo, a.begin() + mid, a.begin() + mid, a.begin() + hi, tmp.begin() + lo);
        copy(tmp.begin() + lo, tmp.begin() + hi, a.begin() + lo);
        return pairs;
    }

public:
    int reversePairs(vector<int>& nums) {
        vector<int> tmp(nums.size());
        return static_cast<int>(sortCount(nums, tmp, 0, nums.size()));
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 3, 2, 3, 1}; assert(s.reversePairs(a) == 2); }
    { vector<int> a{2, 4, 3, 5, 1}; assert(s.reversePairs(a) == 3); }
    { vector<int> a(6, INT_MAX); assert(s.reversePairs(a) == 0); }      // overflow trap
    { vector<int> a{-5, -5}; assert(s.reversePairs(a) == 1); }          // -5 > -10
    { vector<int> a{1}; assert(s.reversePairs(a) == 0); }               // edge
    { vector<int> a{INT_MAX, INT_MIN}; assert(s.reversePairs(a) == 1); }
    mt19937 rng(5);
    for (int iter = 0; iter < 200; ++iter) {
        int n = 1 + rng() % 25;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 21) - 10;
        int expect = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) if ((long long)a[i] > 2LL * a[j]) ++expect;
        assert(s.reversePairs(a) == expect);
    }
    cout << "0493-reverse-pairs: OK\n";
}
