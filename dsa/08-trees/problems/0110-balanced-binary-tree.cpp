/*
 * Problem : Balanced Binary Tree (LeetCode 110)
 * Link    : https://leetcode.com/problems/balanced-binary-tree/
 * Pattern : Trees (DFS with sentinel return value)
 * Level   : Easy
 *
 * Task    : Decide whether, at every node, the two subtree heights differ by at most one.
 * Idea    : Top-down "isBalanced(left) && isBalanced(right) && |h(l)-h(r)|<=1" recomputes heights
 *           and is O(n log n) .. O(n^2). Bottom-up instead: return the height, or -1 as soon as
 *           any subtree is unbalanced, so each node is visited once and failure short-circuits.
 * Time    : O(n)      Space : O(h)
 * Pitfalls: The condition must hold at EVERY node, not only the root (e.g. two long thin arms).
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
    int check(TreeNode* n) {  // height, or -1 if unbalanced somewhere below
        if (!n) return 0;
        int l = check(n->left);
        if (l < 0) return -1;
        int r = check(n->right);
        if (r < 0) return -1;
        if (abs(l - r) > 1) return -1;
        return 1 + max(l, r);
    }

public:
    bool isBalanced(TreeNode* root) { return check(root) >= 0; }
};

int main() {
    Solution s;
    assert(s.isBalanced(build({3, 9, 20, NUL, NUL, 15, 7})) == true);
    assert(s.isBalanced(build({1, 2, 2, 3, 3, NUL, NUL, 4, 4})) == false);
    assert(s.isBalanced(build({})) == true);  // edge: empty tree is balanced
    // Root looks balanced (both sides height 3) but children are not.
    assert(s.isBalanced(build({1, 2, 2, 3, NUL, NUL, 3, 4, NUL, NUL, 4})) == false);
    cout << "0110-balanced-binary-tree: OK\n";
}
