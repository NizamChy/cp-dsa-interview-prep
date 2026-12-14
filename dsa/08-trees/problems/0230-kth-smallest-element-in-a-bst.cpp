/*
 * Problem : Kth Smallest Element in a BST (LeetCode 230)
 * Link    : https://leetcode.com/problems/kth-smallest-element-in-a-bst/
 * Pattern : Trees (BST in-order traversal)
 * Level   : Medium
 *
 * Task    : Return the k-th smallest value (1-indexed) stored in a BST.
 * Idea    : In-order (left, node, right) visits a BST in sorted order, because everything in the
 *           left subtree is smaller than the node and everything on the right is larger. So the
 *           k-th node popped by an iterative in-order walk is the answer, and we can stop there
 *           instead of collecting all n values.
 *           Follow-up (many queries + updates): store subtree sizes in each node; then
 *           compare k with size(left)+1 and descend one side, O(h) per query.
 * Time    : O(h + k)      Space : O(h)
 * Pitfalls: k is 1-indexed. Stop early; do not build the full sorted array unless asked.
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
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) { st.push(cur); cur = cur->left; }  // go as far left as possible
            cur = st.top(); st.pop();                        // next smallest value
            if (--k == 0) return cur->val;
            cur = cur->right;
        }
        return -1;  // k larger than the tree size (not allowed by the constraints)
    }
};

int main() {
    Solution s;
    assert(s.kthSmallest(build({3, 1, 4, NUL, 2}), 1) == 1);
    assert(s.kthSmallest(build({5, 3, 6, 2, 4, NUL, NUL, 1}), 3) == 3);
    assert(s.kthSmallest(build({5, 3, 6, 2, 4, NUL, NUL, 1}), 6) == 6);  // k = n: the maximum
    assert(s.kthSmallest(build({1}), 1) == 1);                            // edge: single node
    cout << "0230-kth-smallest-element-in-a-bst: OK\n";
}
