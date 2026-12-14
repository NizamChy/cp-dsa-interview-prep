/*
 * Problem : Same Tree (LeetCode 100)
 * Link    : https://leetcode.com/problems/same-tree/
 * Pattern : Trees (simultaneous DFS on two trees)
 * Level   : Easy
 *
 * Task    : Tell whether two binary trees have identical shape and identical values.
 * Idea    : Walk both trees in lockstep. Both null -> equal; exactly one null or different
 *           values -> not equal; otherwise recurse on left pairs and right pairs. Correct
 *           because two trees are equal exactly when their roots match AND their left subtrees
 *           are equal AND their right subtrees are equal; the && short-circuits at the first
 *           mismatch.
 * Time    : O(min(n, m))      Space : O(min(h1, h2))
 * Pitfalls: Check the null cases before dereferencing. Same values in a different shape
 *           (e.g. [1,2] vs [1,null,2]) are NOT the same tree.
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
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;
        return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};

int main() {
    Solution s;
    assert(s.isSameTree(build({1, 2, 3}), build({1, 2, 3})) == true);
    assert(s.isSameTree(build({1, 2}), build({1, NUL, 2})) == false);   // same values, different shape
    assert(s.isSameTree(build({1, 2, 1}), build({1, 1, 2})) == false);
    assert(s.isSameTree(nullptr, nullptr) == true);                     // edge: both empty
    assert(s.isSameTree(build({1}), nullptr) == false);
    cout << "0100-same-tree: OK\n";
}
