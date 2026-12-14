/*
 * Problem : Binary Tree Level Order Traversal (LeetCode 102)
 * Link    : https://leetcode.com/problems/binary-tree-level-order-traversal/
 * Pattern : Trees (BFS by level)
 * Level   : Medium
 *
 * Task    : Return the node values grouped by depth, top to bottom, left to right in each group.
 * Idea    : BFS with a queue. A queue is first-in-first-out, so all nodes of depth d are
 *           dequeued before any node of depth d+1 (children are always pushed behind their
 *           parents' level). Snapshot q.size() at the start of each round: exactly that many
 *           nodes form the current level, and their children form the next one. A DFS that
 *           passes the depth and appends to res[depth] also works.
 * Time    : O(n)      Space : O(width) for the queue, up to n/2
 * Pitfalls: Read q.size() once before the inner loop (it changes as children are pushed).
 *           Empty tree returns an empty list, not [[]].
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
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> res;
        if (!root) return res;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int k = (int)q.size();
            vector<int> level;
            level.reserve(k);
            while (k--) {
                TreeNode* c = q.front(); q.pop();
                level.push_back(c->val);
                if (c->left) q.push(c->left);
                if (c->right) q.push(c->right);
            }
            res.push_back(move(level));
        }
        return res;
    }
};

int main() {
    Solution s;
    assert((s.levelOrder(build({3, 9, 20, NUL, NUL, 15, 7})) == vector<vector<int>>{{3}, {9, 20}, {15, 7}}));
    assert((s.levelOrder(build({1})) == vector<vector<int>>{{1}}));
    assert((s.levelOrder(build({})).empty()));  // edge: empty tree
    assert((s.levelOrder(build({1, 2, 3, 4, NUL, NUL, 5})) == vector<vector<int>>{{1}, {2, 3}, {4, 5}}));
    cout << "0102-binary-tree-level-order-traversal: OK\n";
}
