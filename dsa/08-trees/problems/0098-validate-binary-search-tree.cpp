/*
 * Problem : Validate Binary Search Tree (LeetCode 98)
 * Link    : https://leetcode.com/problems/validate-binary-search-tree/
 * Pattern : Trees (BST, pass bounds down)
 * Level   : Medium
 *
 * Task    : Check that every node is strictly greater than all of its left subtree and strictly
 *           smaller than all of its right subtree.
 * Idea    : Comparing a node only with its direct children is wrong. Pass an open interval
 *           (lo, hi) down: going left tightens hi to the node's value, going right tightens lo.
 *           Use long long bounds so INT_MIN / INT_MAX values are still legal. Alternative:
 *           in-order traversal must be strictly increasing (shown as isValidBSTInorder).
 * Time    : O(n)      Space : O(h)
 * Pitfalls: Grandchild violations ([5,4,6,null,null,3,7]: 3 sits right of 5). Duplicates are
 *           invalid here. Sentinel bounds overflow if you use int.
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
    bool ok(TreeNode* n, long long lo, long long hi) {
        if (!n) return true;
        if (n->val <= lo || n->val >= hi) return false;
        return ok(n->left, lo, n->val) && ok(n->right, n->val, hi);
    }

public:
    bool isValidBST(TreeNode* root) { return ok(root, LLONG_MIN, LLONG_MAX); }

    bool isValidBSTInorder(TreeNode* root) {  // iterative in-order, strictly increasing
        stack<TreeNode*> st;
        TreeNode* cur = root;
        bool havePrev = false;
        int prevVal = 0;
        while (cur || !st.empty()) {
            while (cur) { st.push(cur); cur = cur->left; }
            cur = st.top(); st.pop();
            if (havePrev && cur->val <= prevVal) return false;
            havePrev = true;
            prevVal = cur->val;
            cur = cur->right;
        }
        return true;
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, bool>> tests = {
        {{2, 1, 3}, true},
        {{5, 1, 4, NUL, NUL, 3, 6}, false},
        {{5, 4, 6, NUL, NUL, 3, 7}, false},  // grandchild 3 is right of 5
        {{2, 2, 2}, false},                  // duplicates
        {{2147483647}, true},                // edge: INT_MAX value
        {{}, true},                          // edge: empty
    };
    for (auto& [v, want] : tests) {
        TreeNode* t = build(v);
        assert(s.isValidBST(t) == want);
        assert(s.isValidBSTInorder(t) == want);
    }
    cout << "0098-validate-binary-search-tree: OK\n";
}
