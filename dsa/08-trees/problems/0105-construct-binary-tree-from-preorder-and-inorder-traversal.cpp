/*
 * Problem : Construct Binary Tree from Preorder and Inorder Traversal (LeetCode 105)
 * Link    : https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
 * Pattern : Trees (divide and conquer on traversals)
 * Level   : Medium
 *
 * Task    : Rebuild a tree with distinct values from its pre-order and in-order sequences.
 * Idea    : Pre-order always lists a subtree's root first. In-order puts that root between its
 *           left subtree and its right subtree. So: take the next pre-order value as the root,
 *           find it in in-order (hash map, O(1)), everything left of it is the left subtree,
 *           everything right is the right subtree. Recurse left first, because pre-order lists
 *           the whole left subtree before the right one. Linear search instead of the map makes
 *           it O(n^2) on a skewed tree.
 * Time    : O(n)      Space : O(n) map + O(h) recursion
 * Pitfalls: Only works because values are distinct. Must build left before right so the shared
 *           pre-order index advances correctly. Pass index ranges, not copied subarrays.
 */
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};
const int NUL = INT_MIN;

vector<int> toVec(TreeNode* root) {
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
    unordered_map<int, int> pos;  // value -> index in inorder
    int pre = 0;                  // next root in preorder

    TreeNode* go(const vector<int>& preorder, int lo, int hi) {  // inorder range [lo, hi]
        if (lo > hi) return nullptr;
        int v = preorder[pre++];
        TreeNode* node = new TreeNode(v);
        int mid = pos[v];
        node->left = go(preorder, lo, mid - 1);
        node->right = go(preorder, mid + 1, hi);
        return node;
    }

public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        pos.clear();
        pre = 0;
        for (int i = 0; i < (int)inorder.size(); ++i) pos[inorder[i]] = i;
        return go(preorder, 0, (int)inorder.size() - 1);
    }
};

int main() {
    Solution s;
    {
        vector<int> p{3, 9, 20, 15, 7}, in{9, 3, 15, 20, 7};
        assert((toVec(s.buildTree(p, in)) == vector<int>{3, 9, 20, NUL, NUL, 15, 7}));
    }
    {
        vector<int> p{-1}, in{-1};  // edge: single node
        assert((toVec(s.buildTree(p, in)) == vector<int>{-1}));
    }
    {
        vector<int> p{1, 2, 3}, in{3, 2, 1};  // left-skewed chain
        assert((toVec(s.buildTree(p, in)) == vector<int>{1, 2, NUL, 3}));
    }
    {
        vector<int> p{1, 2, 3}, in{1, 2, 3};  // right-skewed chain
        assert((toVec(s.buildTree(p, in)) == vector<int>{1, NUL, 2, NUL, 3}));
    }
    cout << "0105-construct-binary-tree-from-preorder-and-inorder-traversal: OK\n";
}
