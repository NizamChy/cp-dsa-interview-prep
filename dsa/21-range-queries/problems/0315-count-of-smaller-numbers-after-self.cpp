/*
 * Problem : Count of Smaller Numbers After Self (LeetCode 315)
 * Link    : https://leetcode.com/problems/count-of-smaller-numbers-after-self/
 * Pattern : Fenwick tree + coordinate compression (or merge sort)
 * Level   : Hard
 *
 * Task    : For every position, count how many later elements are strictly smaller than it.
 * Idea    : Brute force is O(n^2). Scan from right to left, keeping a Fenwick tree of "how many
 *           of each value have been seen" - exactly the elements to the right. The answer for
 *           nums[i] is then a prefix count over values strictly below nums[i], one O(log n) query,
 *           followed by inserting nums[i]. Values can be negative or huge, so first compress
 *           them to ranks 1..k (sort + unique + lower_bound), which preserves order.
 *           (Alternative: merge sort counting how many right-half elements jump ahead of each left one.)
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: "strictly smaller": query rank - 1, not rank; equal values; negative values.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> sorted = nums;
        sort(sorted.begin(), sorted.end());
        sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
        int k = sorted.size();
        vector<int> bit(k + 1, 0);
        vector<int> ans(n);
        for (int i = n - 1; i >= 0; --i) {
            int pos = lower_bound(sorted.begin(), sorted.end(), nums[i]) - sorted.begin() + 1;  // 1..k
            int smaller = 0;
            for (int j = pos - 1; j > 0; j -= j & -j) smaller += bit[j];
            ans[i] = smaller;
            for (int j = pos; j <= k; j += j & -j) ++bit[j];
        }
        return ans;
    }
};

int main() {
    Solution s;
    { vector<int> a{5, 2, 6, 1}; assert((s.countSmaller(a) == vector<int>{2, 1, 1, 0})); }
    { vector<int> a{-1}; assert((s.countSmaller(a) == vector<int>{0})); }               // edge
    { vector<int> a{-1, -1}; assert((s.countSmaller(a) == vector<int>{0, 0})); }        // equal values
    { vector<int> a{3, 2, 1}; assert((s.countSmaller(a) == vector<int>{2, 1, 0})); }
    mt19937 rng(99);
    for (int iter = 0; iter < 200; ++iter) {
        int n = 1 + rng() % 25;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 11) - 5;
        vector<int> expect(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) if (a[j] < a[i]) ++expect[i];
        assert((s.countSmaller(a) == expect));
    }
    cout << "0315-count-of-smaller-numbers-after-self: OK\n";
}
