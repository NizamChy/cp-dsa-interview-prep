/*
 * Problem : Subtree of Another Tree (LeetCode 572)
 * Link    : https://leetcode.com/problems/subtree-of-another-tree/
 * Pattern : Trees (DFS + tree equality)
 * Level   : Easy
 *
 * Task    : Decide whether some node of the big tree roots a subtree identical to the small tree.
 * Idea    : For each node of root, run the Same-Tree check against subRoot. O(n*m) worst case,
 *           which is what interviewers expect first. Follow-up: serialize both trees in preorder
 *           with explicit null markers and value delimiters, then substring-search with KMP, or
 *           compare Merkle-style subtree hashes, for O(n + m).
 * Time    : O(n * m)      Space : O(h)
 * Pitfalls: Must match all the way down to the leaves (a prefix match is not enough).
 *           In the serialization approach, "12" contains "2": delimit every value (",12," vs ",2,").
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
    bool same(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;
        return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
    }

public:
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if (!root) return subRoot == nullptr;
        return same(root, subRoot) || isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
    }
};

int main() {
    Solution s;
    assert(s.isSubtree(build({3, 4, 5, 1, 2}), build({4, 1, 2})) == true);
    // Node 4's subtree has an extra 0 under 2, so it is not an exact copy.
    assert(s.isSubtree(build({3, 4, 5, 1, 2, NUL, NUL, NUL, NUL, 0}), build({4, 1, 2})) == false);
    assert(s.isSubtree(build({1}), build({1})) == true);    // edge: whole tree
    assert(s.isSubtree(build({12}), build({2})) == false);  // serialization trap
    assert(s.isSubtree(build({1, 1}), build({1})) == true); // match at a leaf, not the root
    cout << "0572-subtree-of-another-tree: OK\n";
}
