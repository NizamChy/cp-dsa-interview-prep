/*
 * Problem : Binary Tree Right Side View (LeetCode 199)
 * Link    : https://leetcode.com/problems/binary-tree-right-side-view/
 * Pattern : Trees (BFS by level / DFS right-first)
 * Level   : Medium
 *
 * Task    : List the value you would see at each depth when looking at the tree from the right.
 * Idea    : Looking from the right, at each depth you see the rightmost node of that depth and
 *           it hides the rest. BFS processes each level left to right, so the LAST node popped
 *           in a level is the visible one. Equivalent DFS: visit right
 *           child before left and record a node when its depth equals res.size() (first time
 *           that depth is reached).
 * Time    : O(n)      Space : O(width) BFS / O(h) DFS
 * Pitfalls: The visible node is not always a right child: if a deeper level only exists on the
 *           left side, that left node is visible ([1,2,3,4] -> 1,3,4).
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
    vector<int> rightSideView(TreeNode* root) {
        vector<int> res;
        if (!root) return res;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int k = (int)q.size();
            for (int i = 0; i < k; ++i) {
                TreeNode* c = q.front(); q.pop();
                if (i == k - 1) res.push_back(c->val);  // last node of this level
                if (c->left) q.push(c->left);
                if (c->right) q.push(c->right);
            }
        }
        return res;
    }
};

int main() {
    Solution s;
    assert((s.rightSideView(build({1, 2, 3, NUL, 5, NUL, 4})) == vector<int>{1, 3, 4}));
    assert((s.rightSideView(build({1, NUL, 3})) == vector<int>{1, 3}));
    assert((s.rightSideView(build({})).empty()));                               // edge: empty
    assert((s.rightSideView(build({1, 2, 3, 4})) == vector<int>{1, 3, 4}));      // deepest node is on the left
    cout << "0199-binary-tree-right-side-view: OK\n";
}
