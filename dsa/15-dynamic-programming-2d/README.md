# 15 · Dynamic Programming (2D)

Same idea as 1D DP (solve each subproblem once, build up), but the state needs **two coordinates**:
a cell `(r, c)` of a grid, a pair of prefixes `(i, j)` of two strings, an interval `[l, r]`, a `(day, holding?)`
pair, or `(node, visited-set)`. Read [14-dynamic-programming-1d](../14-dynamic-programming-1d/README.md) first:
the 4 design questions (state, transition, base case, order) and the DP families live there.

## Beginner intuition

**Analogy: a spreadsheet.** Picture a sheet where every cell has a formula that only uses the cell above, the
cell to the left, and the cell diagonally up-left. Type the first row and column by hand, and the spreadsheet
fills itself in, row by row. 2D DP is exactly that: decide what a cell **means**, what formula fills it from
already-filled neighbours, and which cell holds the answer.

**Dry run: Longest Common Subsequence (LC 1143) of `"abcde"` and `"ace"`.**
`dp[i][j]` = LCS length of the first `i` letters of `abcde` and the first `j` letters of `ace`.

- If the two last letters match: `dp[i][j] = dp[i-1][j-1] + 1` (diagonal + 1).
- Otherwise: `dp[i][j] = max(dp[i-1][j], dp[i][j-1])` (drop one letter from either string).
- Row 0 and column 0 are the empty prefix: 0.

```
              ""   a    c    e
        ""  [  0    0    0    0 ]
        a   [  0    1    1    1 ]     a == a -> diagonal 0 + 1
        b   [  0    1    1    1 ]     b matches nothing -> copy max(up, left)
        c   [  0    1    2    2 ]     c == c -> diagonal 1 + 1
        d   [  0    1    2    2 ]
        e   [  0    1    2    3 ]     e == e -> diagonal 2 + 1   <- answer
```

The answer is the bottom-right cell: **3** (`"ace"`). Each row only reads the row above it, so we can keep two
rows (or one row plus a saved diagonal) instead of the whole table.

## Signals

- Two strings/arrays compared together: "edit", "common", "interleave", "subsequence of s equal to t", "match pattern".
- A grid where moves go only right/down (or the values force a direction, LC 329).
- "Choose an order to remove/merge/burst" -> interval DP over `[l, r]` (think about the **last** action).
- A process over time with a few modes (holding a stock, in cooldown) -> state machine `dp[day][mode]`.
- `n <= 20` and "visit all / subset" -> bitmask DP over `(mask, last)`.
- Knapsack with item index + capacity (count of ways, target sums).

## Templates

```cpp
// Two-sequence DP, full table (easy to read, easy to reconstruct the answer)
int n = a.size(), m = b.size();
vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
for (int i = 0; i <= n; ++i) dp[i][0] = baseRow(i);   // e.g. i for edit distance, 0 for LCS
for (int j = 0; j <= m; ++j) dp[0][j] = baseCol(j);
for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= m; ++j)
        dp[i][j] = a[i-1] == b[j-1] ? dp[i-1][j-1] + matchGain
                                    : best(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]) + cost;

// Same thing with one row: save the diagonal before overwriting it
vector<int> d(m + 1);
for (int i = 1; i <= n; ++i) {
    int diag = d[0];                 // dp[i-1][0]
    d[0] = baseRow(i);
    for (int j = 1; j <= m; ++j) {
        int up = d[j];               // dp[i-1][j]
        d[j] = f(diag, up, d[j-1]);  // d[j-1] is dp[i][j-1]
        diag = up;
    }
}

// Interval DP: last action inside (l, r)
for (int len = 2; len < n; ++len)
    for (int l = 0; l + len < n; ++l) {
        int r = l + len;
        for (int k = l + 1; k < r; ++k) dp[l][r] = max(dp[l][r], dp[l][k] + gain(l, k, r) + dp[k][r]);
    }

// Memoised DFS on a DAG (grid with strictly increasing moves)
int dfs(int r, int c) {
    if (memo[r][c]) return memo[r][c];
    int best = 1;
    for (auto [dr, dc] : dirs) if (inside && g[nr][nc] > g[r][c]) best = max(best, 1 + dfs(nr, nc));
    return memo[r][c] = best;
}

// Bitmask BFS: state (node, mask), unweighted edges
dist[v][1 << v] = 0 for all v; BFS; answer = first time mask == (1 << n) - 1
```

## Complexity

| Shape | States | Time | Space after rolling |
|---|---|---|---|
| Grid `m x n` | `m*n` | `O(m*n)` | `O(n)` |
| Two strings | `(n+1)(m+1)` | `O(n*m)` | `O(min(n, m))` |
| Interval | `n^2` | `O(n^3)` (split point) | `O(n^2)` |
| Bitmask | `2^n * n` | `O(2^n * n^2)` | `O(2^n * n)` |
| Knapsack | `items * capacity` | same | `O(capacity)` |

## Common pitfalls

- Using string indices where prefix lengths are meant: `dp[i][j]` talks about `a[i-1]` and `b[j-1]`.
- Wrong base row/column (edit distance: `dp[i][0] = i`, not 0).
- Rolling one row and overwriting the diagonal before reading it.
- Loop order in knapsack counting: coins outer = combinations (LC 518), amount outer = permutations (LC 377).
- Interval DP must iterate by **length**, not by `l` from 0, or sub-intervals are not ready.
- Bitmask: marking a node visited without the mask (revisiting a node with more nodes covered is progress).
- Intermediate overflow in counting DPs (LC 115, 518): use 64-bit unsigned or a modulus.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 62 | [Unique Paths](https://leetcode.com/problems/unique-paths/) | Medium | [0062](problems/0062-unique-paths.cpp) | above + left; or `C(m+n-2, m-1)` |
| 64 | [Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) | Medium | [0064](problems/0064-minimum-path-sum.cpp) | `g + min(above, left)`, one rolling row |
| 1143 | [Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) | Medium | [1143](problems/1143-longest-common-subsequence.cpp) | match -> diagonal + 1, else max(up, left) |
| 309 | [Best Time to Buy and Sell Stock with Cooldown](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/) | Medium | [0309](problems/0309-best-time-to-buy-and-sell-stock-with-cooldown.cpp) | state machine hold / sold / rest |
| 518 | [Coin Change II](https://leetcode.com/problems/coin-change-ii/) | Medium | [0518](problems/0518-coin-change-ii.cpp) | coins outer loop counts combinations |
| 494 | [Target Sum](https://leetcode.com/problems/target-sum/) | Medium | [0494](problems/0494-target-sum.cpp) | reduce to counting subsets with sum `(total+target)/2` |
| 97 | [Interleaving String](https://leetcode.com/problems/interleaving-string/) | Medium | [0097](problems/0097-interleaving-string.cpp) | `ok(i,j)` from `ok(i-1,j)` or `ok(i,j-1)` |
| 329 | [Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) | Hard | [0329](problems/0329-longest-increasing-path-in-a-matrix.cpp) | strict increase = DAG; memoised DFS |
| 115 | [Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) | Hard | [0115](problems/0115-distinct-subsequences.cpp) | skip `s[i]` or match it; 1D with downward j |
| 72 | [Edit Distance](https://leetcode.com/problems/edit-distance/) | Medium | [0072](problems/0072-edit-distance.cpp) | 1 + min(delete, insert, replace) |
| 312 | [Burst Balloons](https://leetcode.com/problems/burst-balloons/) | Hard | [0312](problems/0312-burst-balloons.cpp) | interval DP on the LAST balloon popped |
| 10 | [Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) | Hard | [0010](problems/0010-regular-expression-matching.cpp) | `x*`: skip it or consume one char and stay |
| 847 | [Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) | Hard | [0847](problems/0847-shortest-path-visiting-all-nodes.cpp) | BFS over `(node, mask)` states |

## Practice ladder (easy to hard)

1. [LeetCode 63 - Unique Paths II](https://leetcode.com/problems/unique-paths-ii/) (obstacles)
2. [LeetCode 120 - Triangle](https://leetcode.com/problems/triangle/)
3. [AtCoder DP Contest H - Grid 1](https://atcoder.jp/contests/dp/tasks/dp_h) and [CSES 1638 - Grid Paths](https://cses.fi/problemset/task/1638)
4. [LeetCode 221 - Maximal Square](https://leetcode.com/problems/maximal-square/)
5. [AtCoder DP Contest F - LCS](https://atcoder.jp/contests/dp/tasks/dp_f) (print the subsequence, not just its length)
6. [CSES 1639 - Edit Distance](https://cses.fi/problemset/task/1639) and [CSES 1158 - Book Shop](https://cses.fi/problemset/task/1158) (0/1 knapsack)
7. [LeetCode 516 - Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) and [LeetCode 44 - Wildcard Matching](https://leetcode.com/problems/wildcard-matching/)
8. [AtCoder DP Contest L - Deque](https://atcoder.jp/contests/dp/tasks/dp_l) and [N - Slimes](https://atcoder.jp/contests/dp/tasks/dp_n) (interval DP)
9. [CSES 1744 - Rectangle Cutting](https://cses.fi/problemset/task/1744)
10. [AtCoder DP Contest O - Matching](https://atcoder.jp/contests/dp/tasks/dp_o) (bitmask DP)

## Interview Q&A

**Q: Edit distance in O(m) memory: and can you still print the edits?**
A: One rolling row gives the distance. Printing the edits normally needs the full table to backtrack; to keep
O(m) memory use Hirschberg's divide and conquer (find the middle split with forward and backward passes,
recurse), which stays O(n*m) time.

**Q: Why does Burst Balloons pick the LAST balloon rather than the first?**
A: If `k` is popped last in `(l, r)`, its neighbours at that moment are exactly `l` and `r`, and the left and
right parts never interact, so they are independent subproblems. Picking the first balloon makes its
neighbours change later, coupling the two sides.

**Q: Coin Change II vs Combination Sum IV: same code, different answer?**
A: Loop order. Coins outer: each combination is built in a fixed coin order, counted once. Amount outer: every
order of the same coins is counted separately (permutations).

**Q: LC 329 has no visited set: why is that safe?**
A: Moves go to strictly larger values, so no path can return to a cell: the graph is a DAG. Memoised DFS on a
DAG computes the longest path in O(V + E).

**Q: How would you reconstruct the LCS string?**
A: Keep the full table and walk back from `(n, m)`: if the letters match, output it and go diagonal; otherwise
move to whichever of up/left holds the larger value. Reverse at the end.

**Q: In LC 847, why BFS and not DFS?**
A: Every move costs 1, so BFS visits states in increasing distance and the first full-mask state found is
optimal. With weighted edges it becomes Dijkstra over `(node, mask)` or the Held-Karp DP.

**Q: What is the time complexity of regex matching, and what does real-world regex do?**
A: O(|s| * |p|) for this DP. Backtracking engines (PCRE) can be exponential on crafted patterns; RE2 (from
Google) compiles to an automaton and guarantees linear time in the input.

**Q: Unique Paths with m, n up to 1e9 and answer modulo p?**
A: Use the formula `C(m+n-2, m-1) mod p` with factorials and modular inverses (Lucas' theorem if p is small).

## Follow-ups Google likes

- Space-optimise any of these to one or two rows, and explain which cells each update reads.
- Edit distance with different costs per operation; or "is the edit distance <= k?" (band DP, O(n*k)).
- Stock problems family: at most k transactions (LC 188), transaction fee (LC 714).
- Unique Paths with obstacles (LC 63); min path sum when moves can go in 4 directions (now Dijkstra).
- Wildcard matching (LC 44) vs regex: compare the `*` semantics.
- LC 847 generalised to weighted graphs -> TSP; why `n` must stay around 20.
