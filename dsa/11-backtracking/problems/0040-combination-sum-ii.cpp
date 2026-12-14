/*
 * Problem : Combination Sum II (LeetCode 40)
 * Link    : https://leetcode.com/problems/combination-sum-ii/
 * Pattern : Backtracking (single use + skip duplicates)
 * Level   : Medium
 *
 * Task    : From numbers that may repeat (each array slot usable once), list every distinct
 *           combination summing to the target.
 * Idea    : Combine the two tricks already seen: recurse with i+1 so each slot is used at most
 *           once (like Subsets), and after sorting skip c[i] == c[i-1] when i > start so the same
 *           value is not tried twice at one depth (like Subsets II). The skip is safe because the
 *           second copy at the same depth would only regenerate combinations already produced by
 *           the first copy. Sorting also allows an early break once c[i] > remaining.
 * Time    : O(2^n * n) worst case      Space : O(n)
 * Pitfalls: Skip condition i > start, not i > 0. Break (not continue) on c[i] > remain, which is
 *           valid only because the array is sorted.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(const vector<int>& c, int start, int remain, vector<int>& path, vector<vector<int>>& res) {
        if (remain == 0) { res.push_back(path); return; }
        for (int i = start; i < (int)c.size(); ++i) {
            if (c[i] > remain) break;
            if (i > start && c[i] == c[i - 1]) continue;
            path.push_back(c[i]);
            go(c, i + 1, remain - c[i], path, res);
            path.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> res;
        vector<int> path;
        go(candidates, 0, target, path, res);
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
    { vector<int> c{10, 1, 2, 7, 6, 1, 5}; assert((norm(s.combinationSum2(c, 8)) == norm({{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}}))); }
    { vector<int> c{2, 5, 2, 1, 2}; assert((norm(s.combinationSum2(c, 5)) == norm({{1, 2, 2}, {5}}))); }
    { vector<int> c{1, 1, 1}; assert((s.combinationSum2(c, 5).empty())); }  // edge: sum too small
    { vector<int> c{1, 1}; assert((s.combinationSum2(c, 2) == vector<vector<int>>{{1, 1}})); }
    cout << "0040-combination-sum-ii: OK\n";
}
