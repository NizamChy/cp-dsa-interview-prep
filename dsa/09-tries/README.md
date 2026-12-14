# 09 · Tries (prefix trees)

A trie stores a set of strings as a tree where each edge is one character and each node stands for
the prefix spelled by the path from the root. Words that share a prefix share the nodes for it.
A **binary trie** is the same idea over the bits of integers, and it is the standard tool for
"maximise / minimise XOR" questions.

## Beginner intuition

Think of a paper dictionary with thumb tabs. To find "cart" you open the **c** section, then within
it the **ca** pages, then **car**, then **cart**. You never look at words starting with "d"; you
only ever narrow down one letter at a time. A trie is that dictionary turned into a tree: each
step you pick the branch for the next letter. Asking "is there any word starting with `ca`?" is
answered the moment you reach the `ca` branch, no matter how many million words the book has.

**Dry run: insert `car`, `cat`, `do`, then query**

```
After inserting:        (root)
                        /    \
                       c      d
                       |      |
                       a      o*
                      / \
                     r*  t*          (* = a word ends here)
```

| Step | Operation         | Path walked          | What happens                          | Result |
|------|-------------------|----------------------|---------------------------------------|--------|
| 1    | insert "car"      | root→c→a→r           | create c, a, r; mark r                | –      |
| 2    | insert "cat"      | root→c→a→t           | c, a already exist; create t; mark t  | –      |
| 3    | insert "do"       | root→d→o             | create d, o; mark o                   | –      |
| 4    | search "ca"       | root→c→a             | path exists, but `a` is not marked    | false  |
| 5    | startsWith "ca"   | root→c→a             | path exists                           | true   |
| 6    | search "cat"      | root→c→a→t           | path exists and `t` is marked         | true   |
| 7    | startsWith "cow"  | root→c→(no `o`)      | fall off the trie                     | false  |

Notice step 2 reused the `c` and `a` nodes: that sharing is the whole point.

## Signals in the problem statement

- "prefix", "starts with", "autocomplete", "suggestions as you type", "dictionary of words".
- Many words searched in one grid/text at the same time (Word Search II, multi-pattern matching).
- Wildcard search over a word set (`.` matches any letter).
- "maximum XOR of a pair", "XOR with a query value", "k-th smallest XOR": binary trie over bits.
- Constraints like "sum of word lengths ≤ 10^5" (the trie size is bounded by total characters).

## Templates

### Pointer trie (lowercase words)

```cpp
struct Node {
    array<Node*, 26> child{};   // nullptr = no edge
    bool isEnd = false;          // a word ends here (keep extra data here: count, word, top-3 ...)
};

void insert(Node* root, const string& w) {
    Node* cur = root;
    for (char c : w) {
        int i = c - 'a';
        if (!cur->child[i]) cur->child[i] = new Node();
        cur = cur->child[i];
    }
    cur->isEnd = true;
}

Node* walk(Node* root, const string& s) {           // node for prefix s or nullptr
    Node* cur = root;
    for (char c : s) if (!(cur = cur->child[c - 'a'])) return nullptr;
    return cur;
}
```

### Array-pool trie (faster, no `new`; good for contests)

```cpp
vector<array<int, 26>> nxt(1);   // node 0 = root, 0 also means "missing"
vector<int> endCount(1);
void insert(const string& w) {
    int cur = 0;
    for (char c : w) {
        int i = c - 'a';
        if (!nxt[cur][i]) { nxt[cur][i] = nxt.size(); nxt.emplace_back(); endCount.push_back(0); }
        cur = nxt[cur][i];
    }
    endCount[cur]++;
}
```

### Binary trie for XOR

```cpp
vector<array<int, 2>> t(1);       // fixed width B bits, most significant first
void add(int x)   { int u = 0; for (int b = B - 1; b >= 0; --b) { int k = x >> b & 1;
                    if (!t[u][k]) { t[u][k] = t.size(); t.push_back({0, 0}); } u = t[u][k]; } }
int maxXor(int x) { int u = 0, r = 0; for (int b = B - 1; b >= 0; --b) { int k = (x >> b & 1) ^ 1;
                    if (t[u][k]) { r |= 1 << b; u = t[u][k]; } else u = t[u][k ^ 1]; } return r; }
```

Store a count per node if you also need deletions (decrement along the path; treat count 0 as missing).

## Complexity

| Operation | Time | Notes |
|---|---|---|
| insert / search / startsWith | O(L) | L = length of the word, independent of how many words are stored |
| build from n words | O(total characters) | |
| memory | O(total characters × alphabet) | 26 pointers per node; use `unordered_map`/sorted vector children for big alphabets |
| binary-trie query | O(B) | B = bit width (31 or 32, 63 for 64-bit) |

Compared with a hash set: same O(L) for exact lookup, but a hash set cannot answer prefix queries
without scanning, and a trie gives sorted (lexicographic) iteration for free with a DFS.

## Common pitfalls

- Forgetting the end-of-word flag: "app" is a prefix of "apple" but not a stored word.
- Wildcard search must still match the full length.
- Word Search II: report each word once (clear it at its node) and restore grid cells after DFS.
- Memory: 26 pointers × 8 bytes per node adds up; for 10^6 characters that is ~200 MB. Use the
  array pool or map children when memory matters.
- Binary trie: all numbers must use the same bit width, and you must go from the high bit down.
- Mixing up `char - 'a'` when input may contain uppercase or digits: check the alphabet.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 208 | [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | Medium | [0208](problems/0208-implement-trie-prefix-tree.cpp) | 26 children + end flag |
| 211 | [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | Medium | [0211](problems/0211-design-add-and-search-words-data-structure.cpp) | DFS over all children on `.` |
| 212 | [Word Search II](https://leetcode.com/problems/word-search-ii/) | Hard | [0212](problems/0212-word-search-ii.cpp) | One grid DFS guided by a trie of all words, with pruning |
| 1268 | [Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/) | Medium | [1268](problems/1268-search-suggestions-system.cpp) | Sort, then each node keeps its first 3 words |
| 421 | [Maximum XOR of Two Numbers in an Array](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | Medium | [0421](problems/0421-maximum-xor-of-two-numbers-in-an-array.cpp) | Binary trie, greedily take the opposite bit |

## Practice ladder

1. [LeetCode 14 – Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/) (solve it once with a trie)
2. [LeetCode 720 – Longest Word in Dictionary](https://leetcode.com/problems/longest-word-in-dictionary/)
3. [LeetCode 648 – Replace Words](https://leetcode.com/problems/replace-words/)
4. [LeetCode 677 – Map Sum Pairs](https://leetcode.com/problems/map-sum-pairs/)
5. [Codeforces 706D – Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) (binary trie with deletions)
6. [CSES 1731 – Word Combinations](https://cses.fi/problemset/task/1731) (trie + DP)
7. [LeetCode 1707 – Maximum XOR With an Element From Array](https://leetcode.com/problems/maximum-xor-with-an-element-from-array/) (offline queries + binary trie)
8. [Codeforces 455B – A Lot of Games](https://codeforces.com/problemset/problem/455/B) (game theory on a trie)
9. [LeetCode 336 – Palindrome Pairs](https://leetcode.com/problems/palindrome-pairs/)

## Interview Q&A

**Q1. Why use a trie instead of a hash set of words?**
Exact lookup costs O(L) in both, but a trie also answers "any word with this prefix?" in O(L),
enumerates words in sorted order, and lets one traversal check many words at once (Word Search II).
A hash set would need to hash every prefix or scan every word.

**Q2. What is the memory cost and how do you reduce it?**
Up to (total characters) nodes, each with alphabet-size child slots. Reduce with: map/sorted-vector
children for sparse nodes, an array pool with int indices instead of 8-byte pointers, or a
compressed (radix/Patricia) trie that merges single-child chains into one edge labelled by a string.

**Q3. How do you delete a word?**
Walk to its end node and clear the flag. To free memory, keep a pass-through count on each node,
decrement it along the path, and drop children whose count reaches zero.

**Q4. How would you implement autocomplete ranked by popularity, not alphabetically?**
Store at each node the top-k (word, frequency) pairs of its subtree, updated on insert (a small
sorted list). Queries are then O(prefix length + k). Rebuilding the top-k on frequency updates costs
O(L · k). At Google scale the trie is sharded by prefix and cached.

**Q5. Why is the greedy bit choice in the XOR trie correct?**
Bit b is worth 2^b, which is more than all lower bits combined (2^b − 1). So making the highest
possible bit 1 is never wrong, whatever happens below.

**Q6. Word Search II: what makes the trie version much faster than running Word Search I per word?**
Words sharing a prefix share the grid exploration for that prefix, and the DFS stops as soon as the
current path is not a prefix of any remaining word. Pruning found words (decrementing subtree
counts or removing leaves) shrinks the trie while searching.

**Q7. What is the difference between a trie and a suffix tree / suffix array?**
A trie indexes a set of separate words by their prefixes. A suffix tree is a compressed trie of all
suffixes of one text, so it answers "does pattern P occur anywhere in the text" in O(|P|). A suffix
array is the memory-friendly sorted list of suffixes with the same power plus a binary search.

**Q8. How do you match many patterns inside one long text?**
Build a trie of the patterns and add failure links (Aho–Corasick); the text is scanned once in
O(text + patterns + matches).

## Follow-ups Google likes

- Unicode / large alphabets: children in a hash map, or a ternary search tree.
- Very large dictionary: compressed trie, or store on disk and keep only the top levels in memory.
- Fuzzy search ("did you mean"): DFS the trie while maintaining one row of the edit-distance DP.
- Concurrency: many readers, few writers — copy-on-write subtrees or a read-write lock per shard.
- Count words with a given prefix: keep a pass-through counter per node.
- Max XOR with a constraint (`x ≤ m`): sort queries and numbers, insert numbers lazily (offline).
