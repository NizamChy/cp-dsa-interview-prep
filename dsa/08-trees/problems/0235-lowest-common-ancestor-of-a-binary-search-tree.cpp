/*
 * Problem : Lowest Common Ancestor of a Binary Search Tree (LeetCode 235)
 * Link    : https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/
 * Pattern : Trees (BST property)
 * Level   : Medium
 *
 * Task    : In a BST, return the deepest node that has both given nodes in its subtree.
 * Idea    : Walk down from the root. If both values are smaller, the answer is in the left
 *           subtree; if both are larger, in the right; otherwise the current node is where the
 *           two search paths split, so it is the LCA. No recursion or extra memory needed.
 *           (The general binary-tree LCA, LC 236, ignores ordering and costs O(n).)
 * Time    : O(h)      Space : O(1)
 * Pitfalls: A node is its own ancestor (p may be the LCA of p and q). Use the BST order;
 *           do not fall back to the O(n) general algorithm.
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
        TreeNode* cur = root;
        while (cur) {
            if (p->val < cur->val && q->val < cur->val) cur = cur->left;
            else if (p->val > cur->val && q->val > cur->val) cur = cur->right;
            else return cur;
        }
        return nullptr;
    }
};

int main() {
    Solution s;
    TreeNode* t = build({6, 2, 8, 0, 4, 7, 9, NUL, NUL, 3, 5});
    auto lca = [&](TreeNode* root, int a, int b) {
        return s.lowestCommonAncestor(root, findNode(root, a), findNode(root, b))->val;
    };
    assert(lca(t, 2, 8) == 6);
    assert(lca(t, 2, 4) == 2);  // a node is its own ancestor
    assert(lca(t, 3, 5) == 4);
    assert(lca(t, 7, 9) == 8);
    TreeNode* small = build({2, 1});
    assert(lca(small, 2, 1) == 2);  // edge: two nodes
    cout << "0235-lowest-common-ancestor-of-a-binary-search-tree: OK\n";
}
