/*
 * Problem : Combination Sum (LeetCode 39)
 * Link    : https://leetcode.com/problems/combination-sum/
 * Pattern : Backtracking (unbounded reuse, start index)
 * Level   : Medium
 *
 * Task    : From distinct positive numbers (each usable any number of times), list every multiset
 *           whose sum equals the target.
 * Idea    : Build combinations in non-decreasing index order: after choosing candidates[i], recurse
 *           with start = i (not i+1) so the same number may be chosen again, but never an earlier
 *           one. Fixing the order is what prevents [2,3,2] and [2,2,3] from both appearing: each
 *           multiset has exactly one non-decreasing arrangement. Sorting lets us break out of the
 *           loop as soon as a candidate exceeds the remaining sum, since every later one is larger.
 * Time    : O(N^(T/m + 1)) worst case, T = target, m = smallest candidate      Space : O(T/m) depth
 * Pitfalls: Recurse with i, not i+1 (reuse) and not 0 (duplicates). Positive numbers guarantee
 *           termination; zeros or negatives would loop forever.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(const vector<int>& c, int start, int remain, vector<int>& path, vector<vector<int>>& res) {
        if (remain == 0) { res.push_back(path); return; }
        for (int i = start; i < (int)c.size() && c[i] <= remain; ++i) {
            path.push_back(c[i]);
            go(c, i, remain - c[i], path, res);  // i again: unlimited reuse
            path.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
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
    { vector<int> c{2, 3, 6, 7}; assert((norm(s.combinationSum(c, 7)) == norm({{2, 2, 3}, {7}}))); }
    { vector<int> c{2, 3, 5}; assert((norm(s.combinationSum(c, 8)) == norm({{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}))); }
    { vector<int> c{2}; assert((s.combinationSum(c, 1).empty())); }  // edge: impossible
    { vector<int> c{1}; assert((s.combinationSum(c, 3) == vector<vector<int>>{{1, 1, 1}})); }
    cout << "0039-combination-sum: OK\n";
}
