# 14 · Dynamic Programming (1D)

Dynamic programming (DP) solves a problem by splitting it into **overlapping subproblems**, solving each one
**once**, and building bigger answers from smaller ones. It applies when the problem has
**optimal substructure** (the best answer is built from best answers to subproblems) and the same subproblems
recur. "1D" means the state is a single index or amount: `dp[i]`.

## Beginner intuition

**Analogy: a notebook of answers.** Someone asks you "what is 1+1+1+1+1+1+1+1?" You count: 8. Then they add
"+1" and ask again. You don't recount; you say "9", because you remembered 8. DP is that habit: write down each
small answer in a table, then build the next answer from what is already written.

Plain recursion is like a forgetful person who recounts everything each time: the same small questions get
asked again and again, so the work grows exponentially. DP asks each question once, so the work is
`#questions x work per question`.

**Dry run: House Robber (LC 198) on `[2, 7, 9, 3, 1]`.** You can't take two neighbouring houses.

The state: `dp[i]` = the most money from houses `0..i`.
The choice at house `i`: skip it (`dp[i-1]`), or take it (`dp[i-2] + nums[i]`). Keep the bigger one.

| i | nums[i] | skip = dp[i-1] | take = dp[i-2] + nums[i] | dp[i] |
|---|---|---|---|---|
| 0 | 2 | 0 | 0 + 2 = 2 | **2** |
| 1 | 7 | 2 | 0 + 7 = 7 | **7** |
| 2 | 9 | 7 | 2 + 9 = 11 | **11** |
| 3 | 3 | 11 | 7 + 3 = 10 | **11** |
| 4 | 1 | 11 | 11 + 1 = 12 | **12** |

Answer `dp[4] = 12` (houses 0, 2, 4). Notice that each row reads only the two rows above it, so two variables
are enough: that is **space optimisation**.

## How to design a DP (the 4 questions)

1. **State**: what is the smallest description of a subproblem? Write it in English first:
   "`dp[i]` = number of ways to decode the first `i` characters". If the answer to a subproblem depends on
   something not in the state, the state is missing a dimension.
2. **Transition**: how does `dp[i]` come from smaller states? Think about the **last decision**
   (last step taken, last coin used, whether item `i` is taken).
3. **Base case**: the smallest states whose answers are obvious (`dp[0] = 1` for "ways", `0` for "min cost",
   `-inf`/`INF` for impossible).
4. **Order and answer**: compute states so every dependency is ready (increasing `i`), then say which cell
   is the answer (`dp[n]`, or `max(dp)`).

### Top-down (memoisation) vs bottom-up (tabulation)

| | Top-down: recursion + memo | Bottom-up: loop over a table |
|---|---|---|
| How | Write the recurrence directly; cache results in a map/array | Fill the table in dependency order |
| Pros | Easiest to derive; only visits reachable states | No recursion depth limit; easy to space-optimise; faster constants |
| Cons | Stack overflow on deep recursion (n ~ 1e5+); call overhead | You must find a valid fill order |
| Interview tip | Start here to get a correct answer fast | Convert to this when asked "can you do better on space?" |

### Space optimisation

If `dp[i]` only reads `dp[i-1]` and `dp[i-2]`, keep two variables (LC 70, 198, 746, 91). For knapsack, a 2D
`dp[item][capacity]` collapses to one row; the **loop direction** then decides 0/1 (downward) vs unbounded
(upward).

## Signals: "this smells like DP"

- "Count the number of ways ...", "minimum / maximum cost to ...", "is it possible to ..." **and** the choices
  interact (greedy fails on a small counterexample).
- Brute force is a tree of choices (take/skip, cut here or not), and the same suffix/prefix appears in
  many branches.
- Constraints around `n <= 1000` to `1e4` (O(n^2) fine) or a sum/amount `<= 1e4` (pseudo-polynomial).
- Words: subsequence, partition, split into pieces, climb/jump, decode, knapsack, "choose items with a budget".

### DP recognition checklist

1. Can I write a brute-force recursion `f(state)`? If not, think more about the decision at each step.
2. Do the arguments of `f` repeat across calls? (Draw the recursion tree for n = 5.) Yes -> memoise.
3. How many distinct states are there, and how much work per state? That product is the complexity.
4. Does greedy fail? Find a counterexample (Coin Change: `{1,3,4}`, amount 6). If greedy works, prefer it.
5. Can the table shrink to the last row or last two values?

## Templates

```cpp
// Top-down memo skeleton
vector<int> memo(n + 1, -1);
function<int(int)> f = [&](int i) -> int {
    if (i <= 1) return base(i);
    int& res = memo[i];
    if (res != -1) return res;
    return res = combine(f(i - 1), f(i - 2));
};

// Bottom-up with O(1) space (Fibonacci-style)
int a = base0, b = base1;
for (int i = 2; i <= n; ++i) { int c = combine(a, b); a = b; b = c; }
```

## Classic DP families (with short C++ templates)

**0/1 knapsack** - each item at most once; iterate capacity **downward**.
```cpp
vector<int> dp(W + 1, 0);                         // dp[w] = best value with capacity w
for (int i = 0; i < n; ++i)
    for (int w = W; w >= wt[i]; --w) dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
```

**Unbounded knapsack** - unlimited copies; iterate capacity **upward** (LC 322, 518).
```cpp
for (int i = 0; i < n; ++i)
    for (int w = wt[i]; w <= W; ++w) dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
// Counting: items outer loop = combinations (LC 518); amount outer loop = permutations (LC 377).
```

**LIS** - O(n log n) patience sorting (LC 300).
```cpp
vector<int> tails;
for (int x : a) {
    auto it = lower_bound(tails.begin(), tails.end(), x);   // upper_bound for non-decreasing
    if (it == tails.end()) tails.push_back(x); else *it = x;
}
// answer: tails.size()
```

**LCS / two sequences** - `dp[i][j]` over prefixes (LC 1143, 72, 115, 97). See folder 15.
```cpp
for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j)
    dp[i][j] = a[i-1] == b[j-1] ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
```

**Interval DP** - `dp[l][r]` from smaller intervals; loop by length (LC 312, 5, 516).
```cpp
for (int len = 2; len <= n; ++len) for (int l = 0; l + len - 1 < n; ++l) {
    int r = l + len - 1;
    for (int k = l; k < r; ++k) dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r] + cost(l, r));
}
```

**Grid DP** - `dp[r][c]` from top/left (LC 62, 64).
```cpp
for (int r = 0; r < R; ++r) for (int c = 0; c < C; ++c) {
    if (r == 0 && c == 0) { dp[r][c] = g[r][c]; continue; }
    int up   = r > 0 ? dp[r-1][c] : INF;
    int left = c > 0 ? dp[r][c-1] : INF;
    dp[r][c] = g[r][c] + min(up, left);
}
```

**Bitmask DP** - state includes a set of up to ~20 elements (TSP / Held-Karp, LC 847, 1986).
```cpp
// dp[mask][v] = min cost to visit exactly the set `mask`, ending at v
dp[1 << s][s] = 0;
for (int mask = 1; mask < (1 << n); ++mask) for (int v = 0; v < n; ++v) if (dp[mask][v] < INF)
    for (int u = 0; u < n; ++u) if (!(mask >> u & 1))
        dp[mask | 1 << u][u] = min(dp[mask | 1 << u][u], dp[mask][v] + w[v][u]);
```

**Digit DP** - count numbers in `[0, N]` with some digit property (LC 233, 902, 1012).
```cpp
string D = to_string(N);
// memo over (pos, state) for the non-tight case; tight = still equal to N's prefix
long long go(int pos, int state, bool tight) {
    if (pos == (int)D.size()) return accept(state);
    if (!tight && memo[pos][state] != -1) return memo[pos][state];
    long long res = 0;
    int lim = tight ? D[pos] - '0' : 9;
    for (int d = 0; d <= lim; ++d) res += go(pos + 1, step(state, d), tight && d == lim);
    if (!tight) memo[pos][state] = res;
    return res;
}
```

**DP on trees** - post-order DFS returning a small tuple per node (LC 337 House Robber III, LC 124).
```cpp
// returns {best if node is NOT taken, best if node IS taken}
pair<int,int> dfs(TreeNode* u) {
    if (!u) return {0, 0};
    auto [lSkip, lTake] = dfs(u->left);
    auto [rSkip, rTake] = dfs(u->right);
    int take = u->val + lSkip + rSkip;
    int skip = max(lSkip, lTake) + max(rSkip, rTake);
    return {skip, take};
}
```

## Complexity

`time = #states x transitions per state`; `space = #states` (often reducible to one row).
Coin Change: `amount` states x `#coins` transitions. LIS: `n` states x `n` transitions, or `n log n` with patience.
Pseudo-polynomial (depends on the numeric value `amount`, not its bit length) is fine when the value is small.

## Common pitfalls

- Wrong "infinity": `INT_MAX + 1` overflows. Use `amount + 1`, `1e9`, or `INT_MAX / 2`.
- Base cases: "ways to make 0" is **1** (the empty choice), "min coins for 0" is **0**.
- 0/1 vs unbounded knapsack decided by loop direction; mixing them up silently reuses items.
- Counting problems: intermediate values can overflow even if the answer fits; use `long long`/`unsigned`
  or take a modulus if the problem asks.
- Forgetting a state dimension (House Robber II needs "was the first house used?" -> solved by two runs).
- Memo recursion on `n = 1e5` can overflow the stack; switch to bottom-up.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 70 | [Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) | Easy | [0070](problems/0070-climbing-stairs.cpp) | Fibonacci; last move was 1 or 2 steps |
| 746 | [Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/) | Easy | [0746](problems/0746-min-cost-climbing-stairs.cpp) | `best(i) = min(best(i-1)+c[i-1], best(i-2)+c[i-2])`, top is index n |
| 198 | [House Robber](https://leetcode.com/problems/house-robber/) | Medium | [0198](problems/0198-house-robber.cpp) | Take `i` (+ best up to `i-2`) or skip it |
| 213 | [House Robber II](https://leetcode.com/problems/house-robber-ii/) | Medium | [0213](problems/0213-house-robber-ii.cpp) | Circle: max of robbing `[0..n-2]` and `[1..n-1]` |
| 5 | [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) | Medium | [0005](problems/0005-longest-palindromic-substring.cpp) | Expand around 2n-1 centers |
| 647 | [Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) | Medium | [0647](problems/0647-palindromic-substrings.cpp) | Count every successful center expansion |
| 91 | [Decode Ways](https://leetcode.com/problems/decode-ways/) | Medium | [0091](problems/0091-decode-ways.cpp) | Stairs with validity: 1 digit (not '0') or 2 digits (10..26) |
| 322 | [Coin Change](https://leetcode.com/problems/coin-change/) | Medium | [0322](problems/0322-coin-change.cpp) | Unbounded knapsack min; greedy fails |
| 152 | [Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) | Medium | [0152](problems/0152-maximum-product-subarray.cpp) | Track max and min ending here (negatives swap them) |
| 139 | [Word Break](https://leetcode.com/problems/word-break/) | Medium | [0139](problems/0139-word-break.cpp) | `ok[i]` if some `ok[j]` and `s[j..i)` is a word |
| 300 | [Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/) | Medium | [0300](problems/0300-longest-increasing-subsequence.cpp) | O(n^2) DP and O(n log n) patience `tails` |
| 416 | [Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) | Medium | [0416](problems/0416-partition-equal-subset-sum.cpp) | 0/1 knapsack reachability to `sum/2` (bitset trick) |

## Practice ladder (easy to hard)

1. [LeetCode 1137 - N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/)
2. [AtCoder DP Contest A - Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a) and [B - Frog 2](https://atcoder.jp/contests/dp/tasks/dp_b)
3. [CSES 1633 - Dice Combinations](https://cses.fi/problemset/task/1633)
4. [AtCoder DP Contest C - Vacation](https://atcoder.jp/contests/dp/tasks/dp_c) (state = last activity)
5. [LeetCode 740 - Delete and Earn](https://leetcode.com/problems/delete-and-earn/) (House Robber in disguise)
6. [CSES 1634 - Minimizing Coins](https://cses.fi/problemset/task/1634), [CSES 1635 - Coin Combinations I](https://cses.fi/problemset/task/1635), [CSES 1636 - Coin Combinations II](https://cses.fi/problemset/task/1636) (permutations vs combinations)
7. [AtCoder DP Contest D - Knapsack 1](https://atcoder.jp/contests/dp/tasks/dp_d) then [E - Knapsack 2](https://atcoder.jp/contests/dp/tasks/dp_e) (swap the DP dimension when weights are huge)
8. [Codeforces 455A - Boredom](https://codeforces.com/problemset/problem/455/A)
9. [LeetCode 673 - Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/)
10. [CSES 1145 - Increasing Subsequence](https://cses.fi/problemset/task/1145) (n = 2e5, needs the O(n log n) LIS)

## Interview Q&A

**Q: How do you know a problem is DP and not greedy?**
A: Try to break the greedy rule with a tiny counterexample (coins `{1,3,4}`, amount 6). If local choices can be
undone by later ones and subproblems repeat, it's DP. If you can prove the greedy choice with an exchange
argument, use greedy, which is usually simpler and faster.

**Q: Top-down or bottom-up: which do you write in an interview?**
A: I usually derive the recurrence top-down because it reads like the definition, then convert to bottom-up if
recursion depth is a risk or the interviewer asks for less space. Both have the same asymptotic complexity.

**Q: How do you get the complexity of a DP?**
A: Number of states times the cost of one transition. Then check memory: can the table be reduced to the rows
the transition actually reads?

**Q: Why does 0/1 knapsack iterate capacity downward in 1D?**
A: When computing `dp[w]` we need the previous item's `dp[w - wt]`. Going downward, `dp[w - wt]` has not been
updated yet for the current item, so the item is counted at most once. Upward would let it be used again
(that is the unbounded version).

**Q: The patience-sorting LIS `tails` array: is it the LIS?**
A: No. `tails[k]` is the smallest tail of any increasing subsequence of length `k+1`; its length equals the
LIS length, but the elements may come from different subsequences. To rebuild one, store for each element
the index of its predecessor when it was placed.

**Q: Coin Change gives the min count. How would you return the actual coins?**
A: Store `choice[a]` = the coin that achieved `best[a]`, then walk `a -> a - choice[a]` from `amount` to 0.

**Q: What if `amount` is 1e9 in Coin Change?**
A: The pseudo-polynomial table is impossible. Options: BFS with pruning if coins are few, or exploit structure
(canonical coin systems allow greedy). Mention that the general problem is NP-hard (it's knapsack), so there
is no polynomial algorithm in the bit length unless P = NP.

**Q: When does memoised recursion beat tabulation?**
A: When only a small fraction of states are reachable (sparse states, e.g. a large state space with few
reachable combinations); memo only visits what is needed.

**Q: Word Break with a dictionary of 1e5 words: what changes?**
A: Bound the inner loop by the maximum word length, or walk a trie from each reachable `j`, which avoids
building substrings and stops as soon as no word continues.

## Follow-ups Google likes

- Return the actual solution, not just its value (path reconstruction via parent pointers).
- Reduce space from O(n) to O(1), or from O(n*m) to O(m).
- Climbing Stairs with steps from a set `S`, or with up to `k` steps: generalise the recurrence; for huge `n`
  use matrix exponentiation (O(k^3 log n)).
- House Robber on a tree (LC 337) -> DP on trees returning (take, skip).
- Word Break II (LC 140): return all sentences; discuss output-size blow-up.
- Coin Change counting modulo 1e9+7; permutations vs combinations.
- LIS in 2D (Russian Doll Envelopes, LC 354): sort by width asc, height desc, then LIS on heights.
