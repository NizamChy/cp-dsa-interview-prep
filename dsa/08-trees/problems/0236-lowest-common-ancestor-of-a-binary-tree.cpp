/*
 * Problem : Lowest Common Ancestor of a Binary Tree (LeetCode 236)
 * Link    : https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
 * Pattern : Trees (post-order, combine children's answers)
 * Level   : Medium
 *
 * Task    : In an arbitrary binary tree, return the deepest node having both given nodes below it
 *           (a node counts as below itself).
 * Idea    : dfs(node) returns p or q if it finds one of them in this subtree, the LCA if it found
 *           both, else null. If node is p or q, return it immediately: either the other target
 *           is beneath it (so node is the LCA) or elsewhere (the parent will see both sides).
 *           If the left and right calls both return non-null, p and q are on different sides,
 *           so this node is the lowest point that sees both. Otherwise pass up whichever side
 *           is non-null. Assumes both nodes exist in the tree.
 * Time    : O(n)      Space : O(h)
 * Pitfalls: If p or q might be absent, this returns a wrong node: count matches explicitly.
 *           Compare pointers, not values (values may repeat in general trees).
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

TreeNode* findNode(TreeNode* r, int v) {
    if (!r) return nullptr;
    if (r->val == v) return r;
    TreeNode* f = findNode(r->left, v);
    return f ? f : findNode(r->right, v);
}

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || root == p || root == q) return root;
        TreeNode* l = lowestCommonAncestor(root->left, p, q);
        TreeNode* r = lowestCommonAncestor(root->right, p, q);
        if (l && r) return root;  // p and q split here
        return l ? l : r;
    }
};

int main() {
    Solution s;
    TreeNode* t = build({3, 5, 1, 6, 2, 0, 8, NUL, NUL, 7, 4});
    auto lca = [&](TreeNode* root, int a, int b) {
        return s.lowestCommonAncestor(root, findNode(root, a), findNode(root, b))->val;
    };
    assert(lca(t, 5, 1) == 3);
    assert(lca(t, 5, 4) == 5);  // ancestor of the other
    assert(lca(t, 7, 8) == 3);
    assert(lca(t, 6, 4) == 5);
    TreeNode* two = build({1, 2});
    assert(lca(two, 1, 2) == 1);  // edge: smallest legal tree
    cout << "0236-lowest-common-ancestor-of-a-binary-tree: OK\n";
}
