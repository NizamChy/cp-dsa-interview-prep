/*
 * Problem : Binary Tree Maximum Path Sum (LeetCode 124)
 * Link    : https://leetcode.com/problems/binary-tree-maximum-path-sum/
 * Pattern : Trees (DFS, return one thing / record another)
 * Level   : Hard
 *
 * Task    : Find the largest sum of node values over any non-empty path (any start, any end,
 *           each node used at most once).
 * Idea    : Every path has a unique highest node where it "bends". For a fixed bend node the
 *           best path is val + best downward arm on the left + best downward arm on the right,
 *           where an arm that is negative is dropped (taking 0 instead can only help). The DFS
 *           therefore returns the best single downward arm (val + max(0, left, right)) to the
 *           parent, because a parent can extend only ONE side, and records the two-arm sum at
 *           every node as a candidate answer. Same skeleton as diameter (543), with weights.
 * Time    : O(n)      Space : O(h)
 * Pitfalls: All-negative trees: the answer is the largest single value, so initialise best to
 *           INT_MIN (or root->val), never 0. Do not return the two-armed sum to the parent.
 */
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};
const int NUL = INT_MIN;

TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { cur->left = new TreeNode(v[i]); q.push(cur->left); }
        ++i;
        if (i < v.size() && v[i] != NUL) { cur->right = new TreeNode(v[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

class Solution {
    int best = INT_MIN;
    int arm(TreeNode* n) {  // best sum of a path that starts at n and goes down
        if (!n) return 0;
        int l = max(0, arm(n->left));
        int r = max(0, arm(n->right));
        best = max(best, n->val + l + r);  // path bending at n
        return n->val + max(l, r);
    }

public:
    int maxPathSum(TreeNode* root) {
        best = INT_MIN;
        arm(root);
        return best;
    }
};

int main() {
    Solution s;
    assert(s.maxPathSum(build({1, 2, 3})) == 6);
    assert(s.maxPathSum(build({-10, 9, 20, NUL, NUL, 15, 7})) == 42);  // 15 -> 20 -> 7
    assert(s.maxPathSum(build({-3})) == -3);                            // edge: single negative
    assert(s.maxPathSum(build({-2, -1, -5})) == -1);                    // all negative
    assert(s.maxPathSum(build({2, -1})) == 2);                          // drop the negative arm
    cout << "0124-binary-tree-maximum-path-sum: OK\n";
}
