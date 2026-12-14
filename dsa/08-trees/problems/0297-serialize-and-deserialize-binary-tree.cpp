/*
 * Problem : Serialize and Deserialize Binary Tree (LeetCode 297)
 * Link    : https://leetcode.com/problems/serialize-and-deserialize-binary-tree/
 * Pattern : Trees (pre-order with null markers)
 * Level   : Hard
 *
 * Task    : Design a pair of functions that turn a binary tree into a string and back.
 * Idea    : Pre-order alone is ambiguous, but pre-order WITH an explicit marker for every null
 *           child is not: when reading back, each token is either "#" (this subtree is empty)
 *           or a value (create the node, then read its left subtree, then its right subtree).
 *           The reader consumes tokens in exactly the order the writer produced them, so the
 *           shape is recovered uniquely. Level-order with nulls (LeetCode's own format) also
 *           works; pre-order is the shortest code.
 * Time    : O(n) both ways      Space : O(n) string + O(h) recursion
 * Pitfalls: Negative and multi-digit values need a delimiter. Empty tree must round-trip.
 *           Recursion depth can be n on a skewed tree (use an explicit stack if n is huge).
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

class Codec {
    void write(TreeNode* n, string& out) {
        if (!n) { out += "#,"; return; }
        out += to_string(n->val);
        out += ',';
        write(n->left, out);
        write(n->right, out);
    }
    TreeNode* read(istringstream& in) {
        string tok;
        if (!getline(in, tok, ',') || tok == "#") return nullptr;
        TreeNode* n = new TreeNode(stoi(tok));
        n->left = read(in);
        n->right = read(in);
        return n;
    }

public:
    string serialize(TreeNode* root) {
        string out;
        write(root, out);
        return out;
    }
    TreeNode* deserialize(string s) {
        istringstream in(s);
        return read(in);
    }
};

int main() {
    Codec c;
    vector<vector<int>> trees = {
        {1, 2, 3, NUL, NUL, 4, 5},
        {},                          // edge: empty tree
        {-1000},
        {1, 2, NUL, 3, NUL, 4},      // skewed
        {12, -3, 45, NUL, 7},
    };
    for (auto& v : trees) {
        string enc = c.serialize(build(v));
        assert((toVec(c.deserialize(enc)) == v));
        assert(c.serialize(c.deserialize(enc)) == enc);  // stable round trip
    }
    assert(c.serialize(nullptr) == "#,");
    assert(c.serialize(build({1, 2})) == "1,2,#,#,#,");
    cout << "0297-serialize-and-deserialize-binary-tree: OK\n";
}
