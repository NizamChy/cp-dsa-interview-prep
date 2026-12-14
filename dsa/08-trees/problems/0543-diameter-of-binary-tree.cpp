/*
 * Problem : Diameter of Binary Tree (LeetCode 543)
 * Link    : https://leetcode.com/problems/diameter-of-binary-tree/
 * Pattern : Trees (DFS, return one thing / record another)
 * Level   : Easy
 *
 * Task    : Find the number of edges on the longest path between any two nodes.
 * Idea    : The longest path "bends" at some node: it is height(left) + height(right) there.
 *           One post-order DFS returns the height of each subtree to its parent and, on the
 *           side, updates a global best with left + right. Brute force (height recomputed at
 *           every node) is O(n^2) on a skewed tree.
 * Time    : O(n)      Space : O(h)
 * Pitfalls: The path need not pass through the root. Edges vs nodes (single node -> 0).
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
    int best = 0;
    int height(TreeNode* n) {  // number of nodes on the longest downward path
        if (!n) return 0;
        int l = height(n->left), r = height(n->right);
        best = max(best, l + r);  // edges of the path that bends at n
        return 1 + max(l, r);
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        best = 0;
        height(root);
        return best;
    }
};

int main() {
    Solution s;
    assert(s.diameterOfBinaryTree(build({1, 2, 3, 4, 5})) == 3);
    assert(s.diameterOfBinaryTree(build({1, 2})) == 1);
    assert(s.diameterOfBinaryTree(build({1})) == 0);  // edge: single node
    // Longest path 5-3-2-4-6 avoids the root.
    assert(s.diameterOfBinaryTree(build({1, 2, NUL, 3, 4, 5, NUL, NUL, 6})) == 4);
    cout << "0543-diameter-of-binary-tree: OK\n";
}
