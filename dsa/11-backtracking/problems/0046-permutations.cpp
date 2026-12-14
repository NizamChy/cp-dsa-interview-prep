/*
 * Problem : Permutations (LeetCode 46)
 * Link    : https://leetcode.com/problems/permutations/
 * Pattern : Backtracking (used[] array)
 * Level   : Medium
 *
 * Task    : List every ordering of an array of distinct numbers.
 * Idea    : Fill positions left to right. At each position try every element not yet used, mark
 *           it, recurse, then unmark it. Order matters here (unlike subsets), so there is no start
 *           index: any unused element may go next. The tree has n choices at depth 0, n-1 at
 *           depth 1, ..., giving exactly n! leaves, one per permutation, and the used[] marks
 *           guarantee no element appears twice in one path.
 *           Alternative: swap-based generation in place (swap a[i] into position `pos`).
 * Time    : O(n * n!)      Space : O(n) recursion + used[]
 * Pitfalls: Reset used[i] after the recursive call. With duplicates (LC 47) you also need
 *           sorting + "skip if same as previous and previous unused".
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(const vector<int>& nums, vector<bool>& used, vector<int>& path, vector<vector<int>>& res) {
        if (path.size() == nums.size()) { res.push_back(path); return; }
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (used[i]) continue;
            used[i] = true;
            path.push_back(nums[i]);
            go(nums, used, path, res);
            path.pop_back();
            used[i] = false;
        }
    }

public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> path;
        vector<bool> used(nums.size(), false);
        go(nums, used, path, res);
        return res;
    }
};

int main() {
    Solution s;
    {
        vector<int> a{1, 2, 3};
        auto r = s.permute(a);
        sort(r.begin(), r.end());
        assert((r == vector<vector<int>>{{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}));
    }
    {
        vector<int> a{0, 1};
        auto r = s.permute(a);
        sort(r.begin(), r.end());
        assert((r == vector<vector<int>>{{0, 1}, {1, 0}}));
    }
    {
        vector<int> a{1};  // edge: single element
        assert((s.permute(a) == vector<vector<int>>{{1}}));
    }
    {
        vector<int> a{1, 2, 3, 4, 5, 6};
        auto r = s.permute(a);
        sort(r.begin(), r.end());
        assert(r.size() == 720u);
        assert(unique(r.begin(), r.end()) == r.end());
    }
    cout << "0046-permutations: OK\n";
}
