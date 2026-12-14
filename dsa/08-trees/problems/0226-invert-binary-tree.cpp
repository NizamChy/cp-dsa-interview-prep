/*
 * Problem : Invert Binary Tree (LeetCode 226)
 * Link    : https://leetcode.com/problems/invert-binary-tree/
 * Pattern : Trees (DFS)
 * Level   : Easy
 *
 * Task    : Mirror a binary tree so every node's left and right children trade places.
 * Idea    : A mirrored tree is "the root, with the mirrored RIGHT subtree on the left and the
 *           mirrored LEFT subtree on the right". That definition is itself recursive, so the
 *           code is too: invert both subtrees, then swap the two pointers. It works because the
 *           mirror of a tree only depends on the mirrors of its two subtrees. Every node is
 *           touched once. An iterative BFS/stack version swaps children as nodes are popped and
 *           avoids recursion depth issues on a degenerate (linked-list) tree.
 * Time    : O(n)      Space : O(h) recursion, h = height (O(n) worst case)
 * Pitfalls: Empty tree; swap pointers, not values; do not recurse into an already-swapped child twice.
 */
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};
const int NUL = INT_MIN;  // marks a missing node in level-order input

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

vector<int> toVec(TreeNode* root) {  // level order with NUL holes, trailing NULs trimmed
    vector<int> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* c = q.front(); q.pop();
        if (!c) { out.push_back(NUL); continue; }
        out.push_back(c->val);
        q.push(c->left);
        q.push(c->right);
    }
    while (!out.empty() && out.back() == NUL) out.pop_back();
    return out;
}

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        TreeNode* l = invertTree(root->left);
        TreeNode* r = invertTree(root->right);
        root->left = r;
        root->right = l;
        return root;
    }
};

int main() {
    Solution s;
    assert((toVec(s.invertTree(build({4, 2, 7, 1, 3, 6, 9}))) == vector<int>{4, 7, 2, 9, 6, 3, 1}));
    assert((toVec(s.invertTree(build({2, 1, 3}))) == vector<int>{2, 3, 1}));
    assert(s.invertTree(nullptr) == nullptr);                                       // edge: empty
    assert((toVec(s.invertTree(build({1, 2}))) == vector<int>{1, NUL, 2}));         // lopsided
    cout << "0226-invert-binary-tree: OK\n";
}
