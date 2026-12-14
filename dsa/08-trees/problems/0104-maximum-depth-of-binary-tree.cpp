/*
 * Problem : Maximum Depth of Binary Tree (LeetCode 104)
 * Link    : https://leetcode.com/problems/maximum-depth-of-binary-tree/
 * Pattern : Trees (DFS / BFS)
 * Level   : Easy
 *
 * Task    : Count the nodes on the longest root-to-leaf path.
 * Idea    : depth(node) = 1 + max(depth(left), depth(right)), depth(null) = 0. This is correct
 *           because the longest path from a node must continue into one of its two subtrees,
 *           and it should pick the deeper one; the node itself adds 1. This is the "return a
 *           value up the tree" pattern. The BFS alternative counts levels (each BFS round is
 *           exactly one depth), which avoids deep recursion on a skewed tree; both are shown.
 * Time    : O(n)      Space : O(h) for DFS, O(width) for BFS
 * Pitfalls: Depth here counts nodes, not edges (an empty tree is 0, a single node is 1).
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
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }

    int maxDepthBfs(TreeNode* root) {
        if (!root) return 0;
        queue<TreeNode*> q;
        q.push(root);
        int levels = 0;
        while (!q.empty()) {
            ++levels;
            for (int k = (int)q.size(); k > 0; --k) {
                TreeNode* c = q.front(); q.pop();
                if (c->left) q.push(c->left);
                if (c->right) q.push(c->right);
            }
        }
        return levels;
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, int>> tests = {
        {{3, 9, 20, NUL, NUL, 15, 7}, 3},
        {{1, NUL, 2}, 2},
        {{}, 0},                       // edge: empty tree
        {{1}, 1},
        {{1, 2, NUL, 3, NUL, 4}, 4},   // left-skewed chain
    };
    for (auto& [v, want] : tests) {
        TreeNode* t = build(v);
        assert(s.maxDepth(t) == want);
        assert(s.maxDepthBfs(t) == want);
    }
    cout << "0104-maximum-depth-of-binary-tree: OK\n";
}
