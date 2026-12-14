/*
 * Problem : Subsets (LeetCode 78)
 * Link    : https://leetcode.com/problems/subsets/
 * Pattern : Backtracking (include / exclude)
 * Level   : Medium
 *
 * Task    : List every subset of an array of distinct numbers.
 * Idea    : Every element has exactly two choices, in or out, so there are 2^n subsets and the
 *           decision tree has 2^n leaves. The "start index" form records the current path at
 *           every node and then tries adding each later element; because we only move forward
 *           (index i+1 onward), each subset is produced exactly once, in one canonical order.
 *           Equivalent iterative idea: bitmask 0..2^n-1, bit i means "take nums[i]".
 * Time    : O(n * 2^n) (2^n subsets, each copied in O(n))      Space : O(n) recursion + output
 * Pitfalls: Push a COPY of the path. Undo the choice (pop_back) after recursing. The empty set
 *           is part of the answer.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(const vector<int>& nums, int start, vector<int>& path, vector<vector<int>>& res) {
        res.push_back(path);  // every node of the decision tree is a subset
        for (int i = start; i < (int)nums.size(); ++i) {
            path.push_back(nums[i]);   // choose
            go(nums, i + 1, path, res);  // explore
            path.pop_back();           // un-choose
        }
    }

public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> path;
        go(nums, 0, path, res);
        return res;
    }
};

vector<vector<int>> norm(vector<vector<int>> v) {  // order-independent comparison
    for (auto& x : v) sort(x.begin(), x.end());
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    {
        vector<int> a{1, 2, 3};
        vector<vector<int>> want{{}, {1}, {1, 2}, {1, 2, 3}, {1, 3}, {2}, {2, 3}, {3}};
        assert((norm(s.subsets(a)) == norm(want)));
    }
    {
        vector<int> a{0};
        assert((norm(s.subsets(a)) == norm({{}, {0}})));
    }
    {
        vector<int> a;  // edge: empty input -> only the empty set
        assert((s.subsets(a) == vector<vector<int>>{{}}));
    }
    {
        vector<int> a{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        auto r = norm(s.subsets(a));
        assert(r.size() == 1024u);
        assert(unique(r.begin(), r.end()) == r.end());  // no duplicates
    }
    cout << "0078-subsets: OK\n";
}
