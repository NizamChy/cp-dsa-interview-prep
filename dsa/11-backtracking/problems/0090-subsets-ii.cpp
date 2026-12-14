/*
 * Problem : Subsets II (LeetCode 90)
 * Link    : https://leetcode.com/problems/subsets-ii/
 * Pattern : Backtracking (skip duplicates at the same depth)
 * Level   : Medium
 *
 * Task    : List every distinct subset of an array that may contain repeated values.
 * Idea    : Sort first so equal values sit next to each other. Use the start-index template from
 *           LC 78, but inside one loop (one depth of the decision tree) skip nums[i] when it equals
 *           nums[i-1] and i > start. Why: choosing the 2nd copy of a value as the next element
 *           would produce exactly the same subtrees as choosing the 1st copy, which we already
 *           explored. Deeper levels may still take the 2nd copy AFTER the 1st, which is how
 *           [2,2] is produced. Generating everything and deduplicating with a set works but
 *           wastes time and memory.
 * Time    : O(n * 2^n)      Space : O(n) recursion + output
 * Pitfalls: Must sort first. The condition is i > start (not i > 0), otherwise [2,2] is lost.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(const vector<int>& nums, int start, vector<int>& path, vector<vector<int>>& res) {
        res.push_back(path);
        for (int i = start; i < (int)nums.size(); ++i) {
            if (i > start && nums[i] == nums[i - 1]) continue;  // same value already tried here
            path.push_back(nums[i]);
            go(nums, i + 1, path, res);
            path.pop_back();
        }
    }

public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        vector<int> path;
        go(nums, 0, path, res);
        return res;
    }
};

vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& x : v) sort(x.begin(), x.end());
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    {
        vector<int> a{1, 2, 2};
        assert((norm(s.subsetsWithDup(a)) == norm({{}, {1}, {1, 2}, {1, 2, 2}, {2}, {2, 2}})));
    }
    {
        vector<int> a{0};  // edge: single element
        assert((norm(s.subsetsWithDup(a)) == norm({{}, {0}})));
    }
    {
        vector<int> a{4, 4, 4, 1, 4};  // 1 in/out times 0..4 fours = 10
        auto r = norm(s.subsetsWithDup(a));
        assert(r.size() == 10u);
        assert(unique(r.begin(), r.end()) == r.end());
    }
    {
        vector<int> a{2, 2, 2};
        assert((norm(s.subsetsWithDup(a)) == norm({{}, {2}, {2, 2}, {2, 2, 2}})));
    }
    cout << "0090-subsets-ii: OK\n";
}
