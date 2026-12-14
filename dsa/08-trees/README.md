# 08 · Trees

A binary tree is a set of nodes where each node has at most two children (`left`, `right`) and
exactly one path from the root. Almost every tree question is solved by a **traversal** (DFS or BFS)
plus a decision about **what each recursive call returns** and **what it receives from its parent**.

## Beginner intuition

Think of a family tree printed upside down: the great-grandparent (the **root**) is at the top,
children hang below, and people with no children are **leaves**. If you ask "how many generations
does this family have?", you do not count everyone yourself. You ask each of your children "how
many generations are below you?", take the larger answer and add one for yourself. Each child does
the same with their children. That "ask the children, combine their answers" habit is recursion on
trees, and it solves most of the problems in this folder.

**Dry run: maximum depth of `[3, 9, 20, null, null, 15, 7]`**

```
        3
       / \
      9   20
         /  \
        15   7
```

Post-order DFS: a node answers only after both children answered.

| Step | Call      | Left answer | Right answer | Returns 1 + max |
|------|-----------|-------------|--------------|-----------------|
| 1    | depth(9)  | 0 (null)    | 0 (null)     | 1               |
| 2    | depth(15) | 0           | 0            | 1               |
| 3    | depth(7)  | 0           | 0            | 1               |
| 4    | depth(20) | 1 (15)      | 1 (7)        | 2               |
| 5    | depth(3)  | 1 (9)       | 2 (20)       | **3**           |

The same tree in BFS (queue) order, one row per level:

| Round | Queue at start | Popped (this level) | Pushed (next level) |
|-------|----------------|---------------------|---------------------|
| 1     | [3]            | 3                   | 9, 20               |
| 2     | [9, 20]        | 9, 20               | 15, 7               |
| 3     | [15, 7]        | 15, 7               | –                   |

Three rounds, so depth 3 again.

## Signals in the problem statement

- "root", "subtree", "ancestor", "path from the root", "leaf", "level", "depth".
- "BST" or "sorted tree": think in-order = sorted order, and O(h) search by comparing with the node.
- "level by level", "row", "right side view", "minimum depth": BFS.
- "any path", "longest path", "maximum sum path": DFS that returns one value and records another.
- "serialize", "reconstruct from traversals": pre-order with null markers / divide by the root.

## Vocabulary: height vs depth

- **Depth** of a node = number of edges from the root down to it (root has depth 0). Measured top-down.
- **Height** of a node = number of edges on the longest path from it down to a leaf (leaf has height 0). Measured bottom-up.
- LeetCode's "maximum depth" counts **nodes**, so it equals height(root) + 1. Always ask which one is meant.
- A tree with `n` nodes has height between `log2(n)` (balanced) and `n - 1` (a chain). Recursion uses O(h) stack, so a
  chain of 10^5 nodes can overflow the stack in some languages; mention the iterative fallback.

## DFS orders

| Order      | Visit sequence         | Typical use |
|------------|------------------------|-------------|
| Pre-order  | node, left, right      | copy / serialize a tree, pass state down (path max, bounds) |
| In-order   | left, node, right      | BST in sorted order, k-th smallest, validate BST |
| Post-order | left, right, node      | anything needing children's answers first: height, diameter, balanced, delete |

### Recursive template

```cpp
// "Return a value up" (post-order): height, diameter, balanced, max path sum.
int dfs(TreeNode* n) {
    if (!n) return 0;                 // base case: answer for an empty subtree
    int l = dfs(n->left), r = dfs(n->right);
    best = max(best, combine(l, r));  // optional: record a global answer at this node
    return 1 + max(l, r);             // what the PARENT needs from this subtree
}

// "Pass state down" (pre-order): good nodes, BST bounds, path sums.
void dfs(TreeNode* n, State s) {
    if (!n) return;
    use(n, s);
    dfs(n->left, update(s, n));
    dfs(n->right, update(s, n));
}
```

### Iterative templates (interviewers ask for these)

```cpp
vector<int> preorder(TreeNode* root) {           // stack, push right first so left pops first
    vector<int> out; if (!root) return out;
    stack<TreeNode*> st; st.push(root);
    while (!st.empty()) {
        TreeNode* n = st.top(); st.pop();
        out.push_back(n->val);
        if (n->right) st.push(n->right);
        if (n->left) st.push(n->left);
    }
    return out;
}

vector<int> inorder(TreeNode* root) {            // go left as far as possible, then visit, then go right
    vector<int> out; stack<TreeNode*> st; TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top(); st.pop();
        out.push_back(cur->val);
        cur = cur->right;
    }
    return out;
}

vector<int> postorder(TreeNode* root) {          // node,right,left with a stack, then reverse
    vector<int> out; if (!root) return out;
    stack<TreeNode*> st; st.push(root);
    while (!st.empty()) {
        TreeNode* n = st.top(); st.pop();
        out.push_back(n->val);
        if (n->left) st.push(n->left);
        if (n->right) st.push(n->right);
    }
    reverse(out.begin(), out.end());
    return out;
}
```

(The true one-stack post-order keeps a `lastVisited` pointer; the reverse trick is the version to write under time pressure.
Morris traversal does in-order in O(1) extra space by temporarily threading right pointers; know that it exists.)

### BFS level-order template

```cpp
vector<vector<int>> levels(TreeNode* root) {
    vector<vector<int>> res; if (!root) return res;
    queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        int k = q.size();                 // freeze the level size BEFORE pushing children
        res.emplace_back();
        while (k--) {
            TreeNode* n = q.front(); q.pop();
            res.back().push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
    return res;
}
```

## BST properties

- For every node: all values in the left subtree < node < all values in the right subtree (the whole subtree, not just
  the child).
- In-order traversal yields the sorted sequence. This is the single most useful fact.
- Search / insert / delete / LCA cost O(h): O(log n) if balanced (AVL, red-black: `std::set`/`std::map`), O(n) if skewed.
- Validate with (low, high) bounds passed down, or with "in-order is strictly increasing".
- Successor of a node: leftmost node of its right subtree, else the nearest ancestor for which it lies in the left subtree.

## Recursion return-value patterns

| Pattern | Returns to parent | Records on the side | Problems |
|---|---|---|---|
| Plain aggregate | height / size / sum | – | 104, 110 |
| Return one, record another | best single downward arm | best path that bends here | 543, 124 |
| Sentinel for failure | height or -1 | – | 110 |
| Found-pointer | p, q, LCA or null | – | 236 |
| State passed down | – | count / validity | 1448, 98 |
| Two trees in lockstep | bool | – | 100, 572 |

## Complexity

Every traversal touches each node once: **O(n) time**. Space is **O(h)** for DFS (call stack) and **O(w)** for BFS,
where `w` is the widest level (up to n/2 in a complete tree).

## Common pitfalls

- Forgetting the `nullptr` base case, or checking `n->left->val` without checking `n->left`.
- Validating a BST by comparing only with direct children.
- Initialising a max with 0 when values can be negative (max path sum, good nodes).
- Reading `q.size()` inside the loop condition of BFS (it changes as children are pushed).
- Confusing edges and nodes in depth/diameter.
- Global/member state that is not reset between calls (LeetCode reuses the `Solution` object).

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 226 | [Invert Binary Tree](https://leetcode.com/problems/invert-binary-tree/) | Easy | [0226](problems/0226-invert-binary-tree.cpp) | Swap children recursively |
| 104 | [Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/) | Easy | [0104](problems/0104-maximum-depth-of-binary-tree.cpp) | 1 + max(children); or count BFS levels |
| 543 | [Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/) | Easy | [0543](problems/0543-diameter-of-binary-tree.cpp) | Return height, record left+right |
| 110 | [Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/) | Easy | [0110](problems/0110-balanced-binary-tree.cpp) | Height or -1 sentinel, one pass |
| 100 | [Same Tree](https://leetcode.com/problems/same-tree/) | Easy | [0100](problems/0100-same-tree.cpp) | Lockstep DFS |
| 572 | [Subtree of Another Tree](https://leetcode.com/problems/subtree-of-another-tree/) | Easy | [0572](problems/0572-subtree-of-another-tree.cpp) | Same-tree at every node; KMP/hash follow-up |
| 235 | [LCA of a BST](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) | Medium | [0235](problems/0235-lowest-common-ancestor-of-a-binary-search-tree.cpp) | Walk down until p and q split |
| 102 | [Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) | Medium | [0102](problems/0102-binary-tree-level-order-traversal.cpp) | BFS with frozen level size |
| 199 | [Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/) | Medium | [0199](problems/0199-binary-tree-right-side-view.cpp) | Last node of each BFS level |
| 1448 | [Count Good Nodes in Binary Tree](https://leetcode.com/problems/count-good-nodes-in-binary-tree/) | Medium | [1448](problems/1448-count-good-nodes-in-binary-tree.cpp) | Pass path max down |
| 98 | [Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) | Medium | [0098](problems/0098-validate-binary-search-tree.cpp) | (lo, hi) bounds or increasing in-order |
| 230 | [Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) | Medium | [0230](problems/0230-kth-smallest-element-in-a-bst.cpp) | Iterative in-order, stop at k |
| 105 | [Construct Tree from Preorder and Inorder](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | [0105](problems/0105-construct-binary-tree-from-preorder-and-inorder-traversal.cpp) | Pre-order gives root, in-order splits sides |
| 124 | [Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | Hard | [0124](problems/0124-binary-tree-maximum-path-sum.cpp) | Return best arm, record best bend; clip negatives |
| 297 | [Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) | Hard | [0297](problems/0297-serialize-and-deserialize-binary-tree.cpp) | Pre-order with `#` null markers |
| 236 | [LCA of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) | Medium | [0236](problems/0236-lowest-common-ancestor-of-a-binary-tree.cpp) | Post-order; both sides non-null means split |

## Practice ladder

Easy to hard, same patterns:

1. [LeetCode 94 – Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) (write it iteratively)
2. [LeetCode 101 – Symmetric Tree](https://leetcode.com/problems/symmetric-tree/)
3. [LeetCode 112 – Path Sum](https://leetcode.com/problems/path-sum/)
4. [LeetCode 103 – Binary Tree Zigzag Level Order Traversal](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/)
5. [CSES 1674 – Subordinates](https://cses.fi/problemset/task/1674) (subtree sizes)
6. [Codeforces 580C – Kefa and Park](https://codeforces.com/problemset/problem/580/C) (pass state down a rooted tree)
7. [CSES 1131 – Tree Diameter](https://cses.fi/problemset/task/1131)
8. [LeetCode 337 – House Robber III](https://leetcode.com/problems/house-robber-iii/) (return a pair up the tree)
9. [CSES 1132 – Tree Distances I](https://cses.fi/problemset/task/1132) (rerooting)
10. [LeetCode 968 – Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/) (greedy post-order states)

## Interview Q&A

**Q1. DFS or BFS for a tree problem: how do you choose?**
BFS when the answer is about levels or the *nearest* something (minimum depth, right side view, level averages); it can
stop at the first level that qualifies. DFS when the answer combines subtree results (height, diameter, path sums) or
needs root-to-node paths. Memory: DFS is O(h), BFS is O(width); for a balanced tree width ~ n/2, so DFS is lighter.

**Q2. What is the space complexity of recursive DFS?**
O(h) for the call stack: O(log n) balanced, O(n) for a chain. Say it explicitly; "O(1) extra space" is wrong for recursion.

**Q3. Your recursion will overflow on a 10^6-node chain. What do you do?**
Convert to an explicit stack (iterative pre/in/post-order), or BFS. For in-order with O(1) space, Morris traversal.

**Q4. Why is checking `left->val < node->val < right->val` not enough to validate a BST?**
The constraint is against every ancestor, not just the parent. `[5,4,6,null,null,3,7]` passes the local check, but 3 is
in 5's right subtree. Pass `(low, high)` bounds down, or check in-order is strictly increasing.

**Q5. How do you find the LCA if nodes have parent pointers?**
Same as the intersection of two linked lists: walk both up; or compute depths, lift the deeper one, then move both up
together. O(h) time, O(1) space.

**Q6. How would you answer many LCA queries on a static tree?**
Binary lifting: `up[k][v]` = 2^k-th ancestor; O(n log n) preprocessing, O(log n) per query. Or Euler tour + sparse-table
RMQ for O(1) queries.

**Q7. Pre-order alone cannot rebuild a tree. Which pairs of traversals can?**
In-order plus either pre-order or post-order (with distinct values). Pre + post is ambiguous when a node has one child.
Pre-order with explicit null markers is enough by itself (that is what 297 uses).

**Q8. How would you find the k-th smallest in a BST that is modified often?**
Augment each node with its subtree size, maintained on insert/delete. Then at each node compare k with
`size(left) + 1` and go one way: O(h) per query.

**Q9. Diameter and max path sum look alike. What is the shared trick?**
Each recursive call returns what the *parent* can extend (one arm) and separately records the best path that *bends*
at the current node (two arms). The returned value and the recorded value are different things.

**Q10. How do you serialize an N-ary tree?**
Pre-order writing each node's value and its child count (or a closing marker after the children); read back recursively.

## Follow-ups Google likes

- Do it iteratively (no recursion), or in O(1) extra space (Morris).
- The tree does not fit in memory / is stored on disk: think B-trees, level-by-level streaming, or serialization formats.
- Many queries on a fixed tree: precompute (Euler tour, subtree sizes, binary lifting).
- What if values are not unique (LCA by value, reconstruction from traversals)?
- Return the path itself, not just its length/sum (keep parent pointers or rebuild on the way back up).
- Generalise to N-ary trees or to a general graph (then you need a visited set).
