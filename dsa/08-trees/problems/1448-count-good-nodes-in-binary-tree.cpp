/*
 * Problem : Count Good Nodes in Binary Tree (LeetCode 1448)
 * Link    : https://leetcode.com/problems/count-good-nodes-in-binary-tree/
 * Pattern : Trees (DFS, pass state down)
 * Level   : Medium
 *
 * Task    : Count nodes whose value is at least as large as every value on the path from the root.
 * Idea    : Pre-order DFS carrying the maximum seen so far on the current root path. A node is
 *           good if val >= maxSoFar; children receive max(maxSoFar, val). This is the
 *           "pass information downward as a parameter" pattern (contrast with diameter,
 *           which returns information upward).
 * Time    : O(n)      Space : O(h)
 * Pitfalls: ">=" not ">" (equal values count). The root is always good. Start with INT_MIN or
 *           the root's value, not 0, because values can be negative.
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
    int dfs(TreeNode* n, int maxSoFar) {
        if (!n) return 0;
        int good = n->val >= maxSoFar ? 1 : 0;
        int m = max(maxSoFar, n->val);
        return good + dfs(n->left, m) + dfs(n->right, m);
    }

public:
    int goodNodes(TreeNode* root) { return root ? dfs(root, root->val) : 0; }
};

int main() {
    Solution s;
    assert(s.goodNodes(build({3, 1, 4, 3, NUL, 1, 5})) == 4);
    assert(s.goodNodes(build({3, 3, NUL, 4, 2})) == 3);
    assert(s.goodNodes(build({1})) == 1);               // edge: single node
    assert(s.goodNodes(build({-1, -2, -3})) == 1);       // negatives: only the root
    cout << "1448-count-good-nodes-in-binary-tree: OK\n";
}
