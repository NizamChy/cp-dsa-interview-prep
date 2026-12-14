# 16 · Greedy

A greedy algorithm builds the answer one step at a time, always taking the choice that looks best **right now**,
and never undoing it. It is fast and short, but it is only correct when you can **prove** that the local choice
never blocks an optimal answer. Most of the interview is that proof.

## Beginner intuition

**Analogy: a movie festival.** You want to watch as many full movies as possible from a list of showtimes, and
you can't be in two at once. Rule: *always pick the movie that ends first* among those you can still reach.
Why? Ending earlier leaves you with at least as much of the day as any other choice, so it can never hurt.
That "it can never hurt" sentence is the whole idea behind greedy correctness.

Compare with making change: with coins `{1, 5, 10, 25}` "take the biggest coin that fits" is optimal, but with
`{1, 3, 4}` and amount 6 it gives `4+1+1` (3 coins) while `3+3` uses 2. Same kind of rule, different coin set,
wrong answer. Greedy needs a reason, not a feeling.

**Dry run: Jump Game II (LC 45) on `[2, 3, 1, 1, 4]`**, fewest jumps to the end. Think of it as BFS in layers:
the indices reachable with `k` jumps form one block; the next block ends at the farthest point any index in
the current block can reach.

| i | nums[i] | farthest = max(farthest, i + nums[i]) | levelEnd (before) | i == levelEnd? | jumps |
|---|---|---|---|---|---|
| 0 | 2 | 2 | 0 | yes -> jump, levelEnd = 2 | 1 |
| 1 | 3 | 4 | 2 | no | 1 |
| 2 | 1 | 4 | 2 | yes -> jump, levelEnd = 4 | 2 |
| 3 | 1 | 4 | 4 | (loop stops before the last index) | **2** |

```
index:   0   1   2   3   4
level 0: [0]
level 1:     [1   2]          reachable with 1 jump
level 2:             [3   4]  reachable with 2 jumps -> the end is here, answer 2
```

## How to prove a greedy choice: the exchange argument

1. Take **any** optimal solution `OPT`.
2. Look at the first place where `OPT` differs from the greedy choice `g`.
3. Show you can **exchange** `OPT`'s choice for `g` without making the result worse or invalid
   (e.g. "`g` ends no later, so everything after still fits").
4. Repeat: `OPT` can be turned into the greedy solution step by step without loss, so greedy is optimal.

Other proof styles: **greedy stays ahead** (after every step, greedy's partial answer is at least as good as
any other's: Jump Game reach) and **forced choice** (the greedy move is the only possible one: the smallest
card in Hand of Straights must start a run).

## Signals

- "Minimum number of ..." / "maximum number of ..." with a simple ordering (by end time, by value, by ratio).
- Sorting by one key makes the decision obvious; the input size (`n` up to 1e5-1e6) rules out O(n^2) DP.
- "Can you reach / complete ..." where tracking one frontier value (farthest reach, tank, balance) suffices.
- Lexicographically smallest/largest result -> monotonic stack greedy (LC 402, 316).
- Constraints with two sides (left and right neighbours) -> two passes (LC 135).

## Templates

```cpp
// 1) Sort + scan (activity selection: max non-overlapping intervals)
sort(v.begin(), v.end(), [](auto& a, auto& b) { return a[1] < b[1]; });   // by end
long long lastEnd = LLONG_MIN; int kept = 0;
for (auto& iv : v) if (iv[0] >= lastEnd) { ++kept; lastEnd = iv[1]; }

// 2) Frontier tracking (Jump Game)
int reach = 0;
for (int i = 0; i < n && i <= reach; ++i) reach = max(reach, i + a[i]);

// 3) Reset on failure (Gas Station / Kadane-style)
int tank = 0, start = 0;
for (int i = 0; i < n; ++i) { tank += gain[i]; if (tank < 0) { start = i + 1; tank = 0; } }

// 4) Monotonic stack for the smallest sequence after k deletions
string st;
for (char d : num) { while (k && !st.empty() && st.back() > d) { st.pop_back(); --k; } st.push_back(d); }

// 5) Two passes for two-sided constraints (Candy)
for (i = 1..n-1)   if (r[i] > r[i-1]) c[i] = c[i-1] + 1;
for (i = n-2..0)   if (r[i] > r[i+1]) c[i] = max(c[i], c[i+1] + 1);

// 6) Smallest-first with a count map (Hand of Straights)
map<int,int> cnt; for (x : hand) ++cnt[x];
for (auto& [x, c] : cnt) if (c) for (v = x; v < x + k; ++v) { if (cnt[v] < c) return false; cnt[v] -= c; }
```

## Complexity

Usually `O(n)` for a scan or `O(n log n)` when a sort or a heap/ordered map is involved, with `O(1)` to `O(n)`
extra space. That speed is the reason to prefer greedy over DP when it is provably correct.

## Common pitfalls

- Trusting a greedy rule without a proof or a counterexample search. Always try 2-3 tiny adversarial inputs.
- Sorting by the wrong key (start vs end; LC 435 needs end).
- Off-by-one on "touching" (does `[1,2]` overlap `[2,3]`? It depends on the problem).
- Forgetting the global feasibility check (Gas Station's `total >= 0`).
- Leftover work after the scan (Remove K Digits: remaining `k` deletions; leading zeros; empty result -> "0").
- Overflow in comparators (`a[1] - b[1]`): compare, don't subtract.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 55 | [Jump Game](https://leetcode.com/problems/jump-game/) | Medium | [0055](problems/0055-jump-game.cpp) | Track farthest reach; fail at the first gap |
| 45 | [Jump Game II](https://leetcode.com/problems/jump-game-ii/) | Medium | [0045](problems/0045-jump-game-ii.cpp) | Implicit BFS levels: jump when the current level ends |
| 134 | [Gas Station](https://leetcode.com/problems/gas-station/) | Medium | [0134](problems/0134-gas-station.cpp) | Tank < 0 at j rules out every start in [s, j]; total >= 0 check |
| 846 | [Hand of Straights](https://leetcode.com/problems/hand-of-straights/) | Medium | [0846](problems/0846-hand-of-straights.cpp) | Smallest card must start a run (forced choice) |
| 1899 | [Merge Triplets to Form Target Triplet](https://leetcode.com/problems/merge-triplets-to-form-target-triplet/) | Medium | [1899](problems/1899-merge-triplets-to-form-target-triplet.cpp) | Discard triplets exceeding target; merge all the rest |
| 763 | [Partition Labels](https://leetcode.com/problems/partition-labels/) | Medium | [0763](problems/0763-partition-labels.cpp) | Extend the piece to each letter's last index; cut ASAP |
| 678 | [Valid Parenthesis String](https://leetcode.com/problems/valid-parenthesis-string/) | Medium | [0678](problems/0678-valid-parenthesis-string.cpp) | Track the range [lo, hi] of open counts |
| 135 | [Candy](https://leetcode.com/problems/candy/) | Hard | [0135](problems/0135-candy.cpp) | Left pass + right pass, take the max |
| 402 | [Remove K Digits](https://leetcode.com/problems/remove-k-digits/) | Medium | [0402](problems/0402-remove-k-digits.cpp) | Monotonic stack: drop a digit bigger than its successor |

## Practice ladder (easy to hard)

1. [LeetCode 455 - Assign Cookies](https://leetcode.com/problems/assign-cookies/)
2. [LeetCode 860 - Lemonade Change](https://leetcode.com/problems/lemonade-change/)
3. [Codeforces 158B - Taxi](https://codeforces.com/problemset/problem/158/B)
4. [CSES 1090 - Ferris Wheel](https://cses.fi/problemset/task/1090) (two pointers + greedy pairing)
5. [CSES 1629 - Movie Festival](https://cses.fi/problemset/task/1629) (the activity-selection story above)
6. [CSES 1074 - Stick Lengths](https://cses.fi/problemset/task/1074) (median minimises total distance)
7. [LeetCode 1029 - Two City Scheduling](https://leetcode.com/problems/two-city-scheduling/) (sort by cost difference)
8. [CSES 1630 - Tasks and Deadlines](https://cses.fi/problemset/task/1630) (exchange argument on order)
9. [LeetCode 871 - Minimum Number of Refueling Stops](https://leetcode.com/problems/minimum-number-of-refueling-stops/) (greedy + max-heap)
10. [LeetCode 630 - Course Schedule III](https://leetcode.com/problems/course-schedule-iii/) (sort by deadline, heap to swap out the longest)

## Interview Q&A

**Q: How do you prove a greedy choice is correct?**
A: Exchange argument: take any optimal solution, find the first decision where it differs from greedy, and show
swapping in the greedy decision keeps it valid and no worse. By induction the greedy solution is optimal. Other
tools: "greedy stays ahead" and "the choice is forced".

**Q: How do you quickly convince yourself a greedy is WRONG?**
A: Search small counterexamples: 2-4 elements, ties, negative numbers, a big item next to small ones. Coin
Change `{1,3,4}` -> 6 and House Robber `[2,1,1,2]` are classic killers. If I can't break it and can sketch an
exchange argument, I go with it and say so.

**Q: Greedy vs DP: how do they relate?**
A: Both need optimal substructure. DP tries every choice for a subproblem; greedy commits to one because it can
prove that choice is safe (the greedy-choice property). When that property fails, fall back to DP.

**Q: Gas Station: why can we skip straight to i + 1 after failing at i?**
A: Every station between the start and i was entered with a non-negative tank. Starting at any of them means
arriving at i with at most the fuel the original start had, so they all fail at i too.

**Q: Jump Game II is "BFS". Where is the queue?**
A: The nodes reachable with exactly k jumps form a contiguous index range, so the queue is just two numbers:
the end of the current level and the farthest index seen so far.

**Q: Valid Parenthesis String: why is clamping `lo` at 0 safe?**
A: A negative open-count means we closed more than we opened: that assignment of `*`s is already invalid. Those
options are dropped; the clamp keeps only the valid ones. All counts between `lo` and `hi` are achievable, so
`lo == 0` at the end means some assignment balances.

**Q: Remove K Digits: why remove the first digit that is bigger than the next one?**
A: Numbers of equal length compare at their first differing digit. Removing such a digit makes an earlier
position smaller, which beats anything we could do further right. The monotonic stack applies this repeatedly
in O(n).

**Q: Candy: why are two passes enough?**
A: Each child's constraints come from the left neighbour and the right neighbour. The left pass gives the
minimum satisfying all left constraints, the right pass the minimum for right constraints; their max satisfies
both and is still a lower bound, so it is minimal.

## Follow-ups Google likes

- Jump Game III/IV/VII (reachability with different move rules; some need BFS, not greedy).
- Gas Station: return every valid start, or handle a stream of stations.
- Hand of Straights with a huge value range: count map + sorted keys, or a queue of "open runs" in O(n log n).
- Remove K Digits -> Smallest Subsequence of Distinct Characters (LC 316/1081), Create Maximum Number (LC 321).
- Task scheduling: minimise total lateness, maximise profit with deadlines (exchange arguments on order).
- "Prove it": expect the interviewer to ask for the exchange argument out loud.
