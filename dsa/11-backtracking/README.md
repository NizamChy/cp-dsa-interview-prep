# 11 · Backtracking

Backtracking is a depth-first search over a **decision tree**: at each step make a choice, recurse
to make the remaining choices, then **undo** the choice and try the next one. It enumerates every
candidate solution, but abandons ("prunes") a partial candidate as soon as it cannot lead to a valid
answer. Use it when the problem asks for **all** combinations / arrangements, or when no polynomial
algorithm is known (N-Queens, Sudoku).

## Beginner intuition

Imagine walking through a maze with a piece of chalk. At every fork you pick a corridor and mark
it. If you hit a dead end, you walk **back** to the last fork, rub out the chalk mark, and try the
next corridor. You never explore a corridor twice from the same fork, and you never keep walking
once you can see the corridor is blocked. Choose, explore, un-choose: that is backtracking.

**Dry run: all subsets of `[1, 2, 3]` with the start-index template**

```
                         []                       <- every node is recorded
              /           |          \
           [1]           [2]          [3]
          /    \          |
      [1,2]   [1,3]     [2,3]
        |
     [1,2,3]
```

| Step | Call `go(start)` | path before | Action                  | Recorded   |
|------|------------------|-------------|-------------------------|------------|
| 1    | go(0)            | []          | record, try 1           | []         |
| 2    | go(1)            | [1]         | record, try 2           | [1]        |
| 3    | go(2)            | [1,2]       | record, try 3           | [1,2]      |
| 4    | go(3)            | [1,2,3]     | record, loop empty, return | [1,2,3] |
| 5    | back in go(2)    | [1,2]       | pop 3; loop ends; return | –         |
| 6    | back in go(1)    | [1]         | pop 2; try 3            | –          |
| 7    | go(3)            | [1,3]       | record, return          | [1,3]      |
| 8    | back in go(0)    | []          | pop 1 ... ; try 2       | –          |
| 9    | go(2)            | [2]         | record, try 3           | [2]        |
| 10   | go(3)            | [2,3]       | record, return          | [2,3]      |
| 11   | back in go(0)    | []          | try 3                   | –          |
| 12   | go(3)            | [3]         | record, return          | [3]        |

8 subsets = 2^3. The start index means we only ever add elements to the **right** of the last one,
so `[2,1]` is never produced as a duplicate of `[1,2]`.

## Signals in the problem statement

- "return **all** possible …", "list every …", "generate all …" (subsets, permutations, partitions, combinations).
- Small input limits: n ≤ 10–20 (factorial/exponential is acceptable), a 9×9 board, word length ≤ 15.
- Constraint satisfaction: placing queens, filling Sudoku, assigning colours with rules.
- Path search where cells cannot be reused (word search in a grid).
- If the question asks only for the **count** or the **best** value, first check whether DP works instead.

## Templates

```cpp
// Generic shape
void backtrack(State& s, Result& res) {
    if (isComplete(s)) { res.push_back(s.path); return; }
    for (Choice c : candidates(s)) {
        if (!valid(s, c)) continue;        // prune early
        apply(s, c);                        // choose
        backtrack(s, res);                  // explore
        undo(s, c);                         // un-choose
    }
}
```

| Family | Loop variable | Recurse with | Duplicates in input? |
|---|---|---|---|
| Subsets / combinations (each item once) | `i = start..n-1` | `i + 1` | sort, `if (i > start && a[i] == a[i-1]) continue;` |
| Combinations with unlimited reuse | `i = start..n-1` | `i` | same skip rule |
| Permutations | `i = 0..n-1`, skip `used[i]` | – | sort, skip if `a[i]==a[i-1] && !used[i-1]` |
| Fixed choices per position (phone letters) | letters of position i | `i + 1` | – |
| Partition a string | end index `j = start..n-1` | `j + 1` | – |
| Grid path | 4 neighbours | next cell | mark cell visited, restore after |

```cpp
// Subsets / combinations
void go(const vector<int>& a, int start, vector<int>& path, vector<vector<int>>& res) {
    res.push_back(path);                       // or only when a target is reached
    for (int i = start; i < (int)a.size(); ++i) {
        if (i > start && a[i] == a[i - 1]) continue;   // only if a is sorted and has duplicates
        path.push_back(a[i]);
        go(a, i + 1, path, res);               // i for unlimited reuse
        path.pop_back();
    }
}

// Permutations
void go(const vector<int>& a, vector<bool>& used, vector<int>& path, vector<vector<int>>& res) {
    if (path.size() == a.size()) { res.push_back(path); return; }
    for (int i = 0; i < (int)a.size(); ++i) {
        if (used[i]) continue;
        used[i] = true; path.push_back(a[i]);
        go(a, used, path, res);
        path.pop_back(); used[i] = false;
    }
}
```

## Complexity

| Problem shape | Number of leaves | Typical total |
|---|---|---|
| Subsets | 2^n | O(n · 2^n) |
| Permutations | n! | O(n · n!) |
| k-combinations | C(n, k) | O(k · C(n, k)) |
| Balanced parentheses | Catalan(n) ≈ 4^n / n^1.5 | O(4^n / √n) |
| Grid word search | R·C starts × 3^(L-1) | O(R·C·3^L) |

The output size is a lower bound, so "optimal" means "no wasted branches", not polynomial.
Recursion depth is the length of one candidate, so space is O(depth) plus output.

## Common pitfalls

- Pushing the `path` by reference into the result, then mutating it (store a copy; `res.push_back(path)` copies).
- Forgetting to undo state (`pop_back`, `used[i] = false`, restore a grid cell) on **every** return path.
- Dedup rule `i > start` vs `i > 0`: the latter also removes valid answers like `[2, 2]`.
- Forgetting to sort before applying the duplicate-skip rule.
- Pruning with `break` instead of `continue` when the candidates are not sorted.
- Returning `[""]` instead of `[]` for empty input (letter combinations).

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 78 | [Subsets](https://leetcode.com/problems/subsets/) | Medium | [0078](problems/0078-subsets.cpp) | Record every node; start index |
| 90 | [Subsets II](https://leetcode.com/problems/subsets-ii/) | Medium | [0090](problems/0090-subsets-ii.cpp) | Sort; skip equal values at the same depth |
| 39 | [Combination Sum](https://leetcode.com/problems/combination-sum/) | Medium | [0039](problems/0039-combination-sum.cpp) | Recurse with `i` (reuse); break when too big |
| 40 | [Combination Sum II](https://leetcode.com/problems/combination-sum-ii/) | Medium | [0040](problems/0040-combination-sum-ii.cpp) | Recurse with `i+1`; skip duplicates |
| 46 | [Permutations](https://leetcode.com/problems/permutations/) | Medium | [0046](problems/0046-permutations.cpp) | `used[]` array, any unused element next |
| 79 | [Word Search](https://leetcode.com/problems/word-search/) | Medium | [0079](problems/0079-word-search.cpp) | Grid DFS, mark and restore; letter-count pruning |
| 131 | [Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/) | Medium | [0131](problems/0131-palindrome-partitioning.cpp) | Choose the first cut; precomputed palindrome table |
| 17 | [Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) | Medium | [0017](problems/0017-letter-combinations-of-a-phone-number.cpp) | Cartesian product, depth = digit index |
| 51 | [N-Queens](https://leetcode.com/problems/n-queens/) | Hard | [0051](problems/0051-n-queens.cpp) | Row by row; column and two diagonal sets |
| 22 | [Generate Parentheses](https://leetcode.com/problems/generate-parentheses/) | Medium | [0022](problems/0022-generate-parentheses.cpp) | `open < n`, `close < open` |
| 37 | [Sudoku Solver](https://leetcode.com/problems/sudoku-solver/) | Hard | [0037](problems/0037-sudoku-solver.cpp) | Bitmasks + fill the most constrained cell first |

## Practice ladder

1. [LeetCode 77 – Combinations](https://leetcode.com/problems/combinations/)
2. [LeetCode 216 – Combination Sum III](https://leetcode.com/problems/combination-sum-iii/)
3. [LeetCode 47 – Permutations II](https://leetcode.com/problems/permutations-ii/)
4. [CSES 1622 – Creating Strings](https://cses.fi/problemset/task/1622)
5. [LeetCode 93 – Restore IP Addresses](https://leetcode.com/problems/restore-ip-addresses/)
6. [CSES 1624 – Chessboard and Queens](https://cses.fi/problemset/task/1624)
7. [LeetCode 52 – N-Queens II](https://leetcode.com/problems/n-queens-ii/)
8. [LeetCode 698 – Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/)
9. [CSES 1625 – Grid Paths](https://cses.fi/problemset/task/1625) (heavy pruning)

## Interview Q&A

**Q1. What is the difference between backtracking and plain DFS?**
DFS explores a graph that already exists. Backtracking explores an implicit tree of partial solutions
that it builds and tears down as it goes (choose / explore / un-choose), and it prunes partial
solutions that cannot succeed.

**Q2. Backtracking vs dynamic programming: when to use which?**
If you must list every solution, backtracking (the output itself is exponential). If you need a
count, a yes/no or an optimum, and subproblems overlap (same remaining state reached by different
paths), use DP or memoised recursion instead. Combination Sum count → coin change DP.

**Q3. How do you avoid duplicate results when the input has duplicates?**
Sort the input, then at a single recursion depth skip an element equal to the previous one
(`i > start && a[i] == a[i-1]`). For permutations, skip `a[i]` if it equals `a[i-1]` and `a[i-1]`
is not currently used. Avoid generating-then-deduplicating with a set: it wastes the exponential work.

**Q4. What is the time complexity of Subsets / Permutations and why can't it be better?**
O(n·2^n) and O(n·n!): there are 2^n subsets and n! permutations, and writing each takes O(n).
Any algorithm must at least output them.

**Q5. How does pruning change complexity in N-Queens / Sudoku?**
The worst-case bound stays exponential, but constraint checks in O(1) (sets/bitmasks) plus ordering
heuristics (most constrained variable first, as in Sudoku MRV) shrink the explored tree by orders of
magnitude. Mention both: data structure for fast checks, and choice ordering.

**Q6. How would you make Word Search faster for many words?**
Build a trie of all words and run one DFS from each cell guided by the trie (LC 212). Also prune
by letter counts and start from the rarer end of the word.

**Q7. How do you produce results in lexicographic order or stop at the k-th one?**
Sort the input and iterate choices in order; the DFS then emits results lexicographically. Keep a
counter and stop when it reaches k (or compute block sizes, e.g. (n−1)! per first digit for the
k-th permutation, to skip whole subtrees).

**Q8. Recursion depth concerns?**
Depth equals the length of one candidate (n ≤ 20 typically), so stack overflow is rarely an issue.
An explicit stack or iterative bitmask enumeration (`for mask in 0..2^n-1`) avoids recursion entirely.

## Follow-ups Google likes

- Return only the count (switch to DP or memoisation if states repeat).
- Return the k-th result without generating the earlier ones.
- Very large n: is there a greedy or DP alternative, or do we need an approximation?
- Parallelise: split the top-level choices across workers.
- N-Queens with bitmasks (`avail = ~(cols | d1 | d2) & full`) for a ~10× speed-up.
- Sudoku generalised to 16×16 / 25×25: dancing links (Algorithm X) or constraint propagation.
