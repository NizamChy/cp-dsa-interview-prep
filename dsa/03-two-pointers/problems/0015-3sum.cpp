/*
 * Problem : 3Sum (LeetCode 15)
 * Link    : https://leetcode.com/problems/3sum/
 * Pattern : Two Pointers (sort + fix one + opposite ends)
 * Level   : Medium
 *
 * Task    : List every distinct triple of values (from three different positions) that sums to zero.
 * Idea    : Brute force is O(n^3). Sort, fix the smallest element a[i], then the remaining problem is
 *           "two values in a sorted suffix summing to -a[i]", which is Two Sum II in O(n). Why
 *           duplicates are avoided: in sorted order, equal values sit together, so skipping a[i] equal
 *           to a[i-1] (and skipping equal neighbours after a hit) means each value combination is
 *           produced exactly once. If a[i] > 0 every later sum is positive, so we stop early.
 * Time    : O(n^2)      Space : O(log n) for sorting (output not counted)
 * Pitfalls: Duplicate triples ([0,0,0,0] must give one triple); fewer than 3 elements;
 *           a hash-set-of-triples dedupe works but is slower and clumsier.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> result;
        for (int i = 0; i + 2 < n; i++) {
            if (nums[i] > 0) break;                          // smallest is positive: no more zeros
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // same first value as before
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sum = nums[i] + nums[l] + nums[r];
                if (sum < 0) l++;
                else if (sum > 0) r--;
                else {
                    result.push_back({nums[i], nums[l], nums[r]});
                    l++;
                    r--;
                    while (l < r && nums[l] == nums[l - 1]) l++;  // skip equal second values
                }
            }
        }
        return result;
    }
};

int main() {
    Solution s;
    {
        vector<int> a{-1, 0, 1, 2, -1, -4};
        auto got = s.threeSum(a);
        sort(got.begin(), got.end());
        assert((got == vector<vector<int>>{{-1, -1, 2}, {-1, 0, 1}}));
    }
    { vector<int> a{0, 1, 1}; assert(s.threeSum(a).empty()); }
    { vector<int> a{0, 0, 0, 0}; assert((s.threeSum(a) == vector<vector<int>>{{0, 0, 0}})); }  // duplicates
    { vector<int> a{1, -1}; assert(s.threeSum(a).empty()); }                                   // too short
    {
        vector<int> a{-2, 0, 1, 1, 2};
        auto got = s.threeSum(a);
        sort(got.begin(), got.end());
        assert((got == vector<vector<int>>{{-2, 0, 2}, {-2, 1, 1}}));
    }
    cout << "0015-3sum: OK\n";
}
