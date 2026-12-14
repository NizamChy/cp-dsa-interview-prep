# 04 · Sliding Window

## The pattern

Keep a contiguous range `[l, r]` of an array or string and move both ends **forward only**. Each step
either extends the window on the right or shrinks it on the left, updating a small summary (sum,
counts, distinct count, max) in O(1). Because each index enters once and leaves once, the whole scan
is O(n) instead of the O(n²) cost of examining every subarray.

* **Fixed size k:** add `a[r]`, remove `a[r-k]`, evaluate when `r >= k-1`.
* **Variable size, "longest valid":** extend r; while invalid, shrink l; record `r - l + 1`.
* **Variable size, "shortest valid":** extend r; while valid, record and shrink l.
* **Window extremes:** a monotonic deque gives the max/min of the window in O(1) amortized.

The window only works when validity is **monotonic**: if `[l, r]` is valid then every window inside
it (for "longest") or containing it (for "shortest") behaves predictably. That is why positive numbers
matter in 209 and why 560 (negatives) needs prefix sums instead.

## Beginner intuition

Imagine looking at a long street through a train window. As the train moves, one house appears on the
right and one disappears on the left. You don't re-count all the houses you can see; you just add the
new one and subtract the old one. A caterpillar is the other picture: its head stretches forward
(r++), and when it gets too long its tail catches up (l++). Neither end ever moves backwards.

**Dry run: Longest Substring Without Repeating Characters on `"abcabcbb"`.**
`last` remembers where each letter was last seen; if the new letter is inside the window, the tail
jumps just past its previous position.

| r | char | last seen before | l after | window | length | best |
|---|---|---|---|---|---|---|
| 0 | a | – | 0 | `a` | 1 | 1 |
| 1 | b | – | 0 | `ab` | 2 | 2 |
| 2 | c | – | 0 | `abc` | 3 | 3 |
| 3 | a | 0 | 1 | `bca` | 3 | 3 |
| 4 | b | 1 | 2 | `cab` | 3 | 3 |
| 5 | c | 2 | 3 | `abc` | 3 | 3 |
| 6 | b | 4 | 5 | `cb` | 2 | 3 |
| 7 | b | 6 | 7 | `b` | 1 | 3 |

Answer: 3. Eight steps for eight characters.

## Signals in the problem statement

* "Contiguous subarray / substring" with "longest", "shortest", "maximum sum of size k", "at most k".
* "Contains all characters of …", "anagram / permutation of p inside s".
* "At most k distinct", "at most k replacements / flips".
* "Maximum / minimum of every window of size k".
* Non-negative values plus a sum constraint (the sum is monotonic in the window size).

## Template

```cpp
// Variable window, LONGEST valid window.
int l = 0, best = 0;
for (int r = 0; r < n; r++) {
    add(a[r]);
    while (!valid()) remove(a[l++]);
    best = max(best, r - l + 1);
}

// Variable window, SHORTEST valid window.
int l = 0, best = INT_MAX;
for (int r = 0; r < n; r++) {
    add(a[r]);
    while (valid()) { best = min(best, r - l + 1); remove(a[l++]); }
}

// Fixed window of size k.
for (int r = 0; r < n; r++) {
    add(a[r]);
    if (r >= k) remove(a[r - k]);
    if (r >= k - 1) evaluate();
}

// Window maximum with a monotonic deque of indices.
deque<int> dq;
for (int i = 0; i < n; i++) {
    if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
    while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
    dq.push_back(i);
    if (i >= k - 1) out.push_back(a[dq.front()]);
}
```

## Complexity

O(n) time: `l` and `r` each move at most n times, so the inner `while` is O(n) **in total** (amortized).
Space is the size of the summary: O(1), O(alphabet), or O(k) for the deque.

## Common pitfalls

* Moving `l` backwards (LC 3 "abba": always `l = max(l, last[c] + 1)`).
* Using a window when values can be negative and the constraint is a sum: validity is not monotonic.
* Off-by-one: window length is `r - l + 1`; fixed window starts at `r - k + 1`.
* Returning `INT_MAX` instead of 0 / `""` when no valid window exists.
* Building substrings inside the loop (O(n) each). Store start and length, cut once at the end.
* Indexing a 26-array with uppercase or non-letters; use 128/256 when the alphabet is unclear.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 121 | [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Easy | [0121-best-time-to-buy-and-sell-stock.cpp](problems/0121-best-time-to-buy-and-sell-stock.cpp) | best buy for each sell day = running minimum |
| 3 | [Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | Medium | [0003-longest-substring-without-repeating-characters.cpp](problems/0003-longest-substring-without-repeating-characters.cpp) | last-seen index, jump `l` forward |
| 424 | [Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/) | Medium | [0424-longest-repeating-character-replacement.cpp](problems/0424-longest-repeating-character-replacement.cpp) | valid iff `len - maxFreq <= k`; maxFreq never decreases |
| 567 | [Permutation in String](https://leetcode.com/problems/permutation-in-string/) | Medium | [0567-permutation-in-string.cpp](problems/0567-permutation-in-string.cpp) | fixed window + count of matching letters |
| 76 | [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) | Hard | [0076-minimum-window-substring.cpp](problems/0076-minimum-window-substring.cpp) | `need[]` + `missing`; expand, then shrink while valid |
| 239 | [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | [0239-sliding-window-maximum.cpp](problems/0239-sliding-window-maximum.cpp) | decreasing deque of indices |
| 209 | [Minimum Size Subarray Sum](https://leetcode.com/problems/minimum-size-subarray-sum/) | Medium | [0209-minimum-size-subarray-sum.cpp](problems/0209-minimum-size-subarray-sum.cpp) | positives make the sum monotonic: shrink while sum ≥ target |
| 438 | [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/) | Medium | [0438-find-all-anagrams-in-a-string.cpp](problems/0438-find-all-anagrams-in-a-string.cpp) | fixed window, compare 26 counts |

## Practice ladder

1. [LeetCode 643 – Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/) – the basic fixed window.
2. [LeetCode 1004 – Max Consecutive Ones III](https://leetcode.com/problems/max-consecutive-ones-iii/) – longest window with at most k zeros.
3. [Codeforces 279B – Books](https://codeforces.com/problemset/problem/279/B) – longest window with sum ≤ t.
4. [CSES 1141 – Playlist](https://cses.fi/problemset/task/1141) – longest window of distinct values.
5. [LeetCode 904 – Fruit Into Baskets](https://leetcode.com/problems/fruit-into-baskets/) – at most 2 distinct.
6. [CSES 1660 – Subarray Sums I](https://cses.fi/problemset/task/1660) – positive values, count windows with sum x.
7. [LeetCode 992 – Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/) – exactly k = atMost(k) − atMost(k−1).
8. [CSES 1076 – Sliding Window Median](https://cses.fi/problemset/task/1076) – two multisets as a balanced window.
9. [LeetCode 862 – Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) – negatives: prefix sums + monotonic deque.

## Interview Q&A

1. **When does a sliding window NOT work?**
   When validity isn't monotonic, e.g. "sum equals k" or "sum ≥ k" with negative numbers: shrinking
   might increase the sum. Use prefix sums + hash map (560) or prefix sums + monotonic deque (862).

2. **Why is the nested `while` still O(n)?**
   `l` only increases and never exceeds `r`, so across the whole run it moves at most n times. Total
   work is O(n) for `r` plus O(n) for `l`.

3. **In 424, why is it OK never to decrease `maxFreq`?**
   The answer is `maxFreq + k` at best. A stale (too high) `maxFreq` only keeps the window from shrinking
   below the best length already found; the answer can only grow when a real higher `maxFreq` appears,
   at which point the value is exact again.

4. **Sliding Window Maximum: compare heap, multiset, and deque.**
   Heap with lazy deletion: O(n log n). Multiset: O(n log k), easy to also get the min or median. Deque:
   O(n) with each index pushed/popped once. The deque is the expected optimal answer.

5. **How would you count subarrays with exactly k distinct values?**
   exactly(k) = atMost(k) − atMost(k−1), where atMost counts windows ending at each r as `r − l + 1`.
   Directly maintaining "exactly k" is awkward because it's not monotonic.

6. **The data is a stream of characters. Can you still find the longest run without repeats?**
   Yes: the algorithm only needs the last-seen index per character and the current `l`, O(alphabet)
   memory. You don't need to store the stream, only the best length (or its start offset).

7. **Minimum Window Substring when t is huge or the alphabet is Unicode?**
   Replace arrays with hash maps; complexity becomes O(|s| + |t|) average. If many queries share s,
   precompute positions of each character and use binary search.

8. **What about the median of each window?**
   Two heaps (or two multisets) holding the low and high halves, with lazy deletion for elements
   leaving the window: O(n log k).

## Follow-ups Google likes

* Return the window itself (start index and length), not just its length.
* "At most k" → "exactly k" (subtract two at-most counts).
* Allow negatives (switch to prefix sums).
* Stock problem variants: unlimited trades (122, sum every rise), at most k trades (DP), cooldown, fees.
* Window over a stream / logs with timestamps (time-based window: evict while `front.time <= now - T`).
* Circular arrays: iterate `2n` and use `i % n`.
