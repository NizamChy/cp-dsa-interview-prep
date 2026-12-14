# 03 · Two Pointers

## The pattern

Two indices walk through a sequence together, and each step moves one of them based on a simple
comparison. Because every move **permanently discards** some candidates, the total number of steps is
O(n) instead of checking all O(n²) pairs. Three common shapes:

1. **Opposite ends** (`l = 0`, `r = n-1`, move inward): sorted pair sums, palindromes, container/water.
2. **Slow writer / fast reader** (same direction): in-place filtering, dedupe, move zeroes.
3. **Two sequences** (one pointer each): merging sorted arrays, subsequence checks.

Plus the **three-way partition** (Dutch national flag) with three pointers.

## Beginner intuition

Think of two people searching a bookshelf sorted by price for two books that together cost exactly
$20. One starts at the cheapest end, the other at the most expensive end. If the pair costs too much,
the person at the expensive end steps toward the middle (only a cheaper book can fix it). If it costs
too little, the person at the cheap end steps inward. They never need to walk back, so together they
walk the shelf once.

**Dry run: Two Sum II on `[2, 3, 4, 7, 11]`, target 10.**

```
step 1:  [2, 3, 4, 7, 11]    l=0 (2), r=4 (11)  sum 13 > 10 -> r--   (11 + anything >= 2 is too big)
          ^            ^
step 2:  [2, 3, 4, 7, 11]    l=0 (2), r=3 (7)   sum  9 < 10 -> l++   (2 + anything <= 7 is too small)
          ^         ^
step 3:  [2, 3, 4, 7, 11]    l=1 (3), r=3 (7)   sum 10 == 10 -> answer (1-based) [2, 4]
             ^      ^
```

Each arrow move throws away one number that can never be part of the answer, which is why the
search is correct and linear.

## Signals in the problem statement

* The input is **sorted** (or sorting it doesn't hurt) and you need pairs / triples with a target sum.
* "In place", "O(1) extra space", "return the new length".
* Palindrome checks, reversing, comparing from both ends.
* "Merge two sorted …", "is X a subsequence of Y".
* Maximize/minimize something defined by two boundaries (container, trapped water).
* Values from a tiny set (0/1/2) to rearrange in one pass.

## Template

```cpp
// Opposite ends on a sorted array.
int l = 0, r = n - 1;
while (l < r) {
    long long cur = (long long)a[l] + a[r];
    if (cur == target) { /* record; then l++, r-- and skip duplicates if needed */ break; }
    if (cur < target) l++;          // a[l] is too small with every remaining partner
    else r--;                       // a[r] is too big with every remaining partner
}

// Slow writer / fast reader: keep elements that pass keep(x), preserving order.
int w = 0;
for (int x : a) if (keep(x)) a[w++] = x;
// a[0..w) is the result

// Merge two sorted arrays from the back into the first (which has spare room).
int i = m - 1, j = n - 1, k = m + n - 1;
while (j >= 0) a[k--] = (i >= 0 && a[i] > b[j]) ? a[i--] : b[j--];
```

## Complexity

O(n) time for each sweep, O(1) extra space. With a sort first: O(n log n). k-Sum generalizes to
O(n^(k-1)) by fixing k-2 elements and running the two-pointer sweep inside.

## Common pitfalls

* Using opposite-end pointers on an **unsorted** array (no monotonic rule to justify the move).
* Duplicate results in 3Sum: skip equal values for the fixed element and after each hit.
* Off-by-one in the loop condition: `l < r` for pairs of distinct indices, `mid <= high` in Dutch flag.
* `size() - 1` as `size_t` underflows for an empty input; keep indices as `int`.
* Overflow in `a[l] + a[r]` (or the 4Sum sum) near `INT_MAX`.
* In Dutch flag, advancing `mid` after swapping with `high`.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 125 | [Valid Palindrome](https://leetcode.com/problems/valid-palindrome/) | Easy | [0125-valid-palindrome.cpp](problems/0125-valid-palindrome.cpp) | ends inward, skip non-alphanumerics |
| 167 | [Two Sum II - Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) | Medium | [0167-two-sum-ii-input-array-is-sorted.cpp](problems/0167-two-sum-ii-input-array-is-sorted.cpp) | too small → l++, too big → r-- |
| 15 | [3Sum](https://leetcode.com/problems/3sum/) | Medium | [0015-3sum.cpp](problems/0015-3sum.cpp) | sort, fix one, Two Sum II on the rest, skip duplicates |
| 11 | [Container With Most Water](https://leetcode.com/problems/container-with-most-water/) | Medium | [0011-container-with-most-water.cpp](problems/0011-container-with-most-water.cpp) | move the shorter wall |
| 42 | [Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/) | Hard | [0042-trapping-rain-water.cpp](problems/0042-trapping-rain-water.cpp) | settle the side with the smaller running max |
| 75 | [Sort Colors](https://leetcode.com/problems/sort-colors/) | Medium | [0075-sort-colors.cpp](problems/0075-sort-colors.cpp) | Dutch national flag: low / mid / high |
| 88 | [Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/) | Easy | [0088-merge-sorted-array.cpp](problems/0088-merge-sorted-array.cpp) | fill from the back |
| 26 | [Remove Duplicates from Sorted Array](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | Easy | [0026-remove-duplicates-from-sorted-array.cpp](problems/0026-remove-duplicates-from-sorted-array.cpp) | slow writer, fast reader |

## Practice ladder

1. [LeetCode 344 – Reverse String](https://leetcode.com/problems/reverse-string/) – the simplest opposite-ends swap.
2. [LeetCode 283 – Move Zeroes](https://leetcode.com/problems/move-zeroes/) – slow writer / fast reader.
3. [LeetCode 392 – Is Subsequence](https://leetcode.com/problems/is-subsequence/) – one pointer per string.
4. [LeetCode 977 – Squares of a Sorted Array](https://leetcode.com/problems/squares-of-a-sorted-array/) – largest square is at one of the ends.
5. [Codeforces 6C – Alice, Bob and Chocolate](https://codeforces.com/problemset/problem/6/C) – two eaters from opposite ends.
6. [CSES 1090 – Ferris Wheel](https://cses.fi/problemset/task/1090) – sort, pair lightest with heaviest.
7. [Codeforces 1324D – Pair of Topics](https://codeforces.com/problemset/problem/1324/D) – rewrite as `c[i] + c[j] > 0`, sort, two pointers.
8. [CSES 1641 – Sum of Three Values](https://cses.fi/problemset/task/1641) – 3Sum with indices.
9. [LeetCode 18 – 4Sum](https://leetcode.com/problems/4sum/) – fix two, sweep two, watch overflow.

## Interview Q&A

1. **Why is it correct to move the pointer at the shorter wall in Container With Most Water?**
   Every container that keeps the shorter wall and swaps the other wall for one further in is narrower
   and still capped by the shorter wall's height, so none can beat the current area. Discarding that
   wall loses nothing. This "exchange/discard" argument is what interviewers want to hear.

2. **3Sum: can you do better than O(n²)?**
   Not in general; 3Sum is conjectured to need about n² time (it is the base of "3SUM-hard" problems).
   Small speedups exist, but O(n²) is the expected interview answer.

3. **3Sum without sorting, or when you must return indices?**
   Hash-based: for each i, run hash-set Two Sum on the rest, O(n²) time and O(n) space, dedupe with a
   set of sorted triples. For indices, sort pairs of (value, index).

4. **Trapping Rain Water: explain the three solutions and their trade-offs.**
   Prefix/suffix max arrays (O(n) time, O(n) space, simplest to explain); monotonic stack (O(n), fills
   water layer by layer, useful when water is computed horizontally); two pointers (O(n), O(1) space).
   2-D version (LC 407) needs a min-heap BFS from the border.

5. **Two pointers vs sliding window: what is the difference?**
   A sliding window is two pointers moving in the **same** direction where the elements between them
   form the current candidate (a contiguous range). Opposite-end two pointers look only at the two
   endpoints.

6. **Merge Sorted Array: why fill from the back?**
   The free space is at the back of nums1. Filling from the front would overwrite unread nums1 values.
   From the back, the write index is always ahead of the read index of nums1.

7. **Sort Colors with k colors?**
   Counting sort in O(n + k) with two passes, or repeated partitioning O(n log k). Dutch flag is
   the special case k = 3 in one pass.

8. **What if the input is a stream or a linked list?**
   Same-direction pointers work on linked lists (fast/slow pointers, see 07). Opposite-end pointers need
   random access or a doubly linked list. For streams, you can't go back, so store a window or a hash.

## Follow-ups Google likes

* Return all pairs / count pairs instead of one pair (handle duplicates carefully).
* k-Sum for general k (recursion down to Two Sum II).
* 3Sum Closest (LC 16) and 3Sum Smaller: same sweep, different bookkeeping.
* Valid Palindrome II: allow deleting one character (on the first mismatch, try skipping either side).
* Remove duplicates but keep at most two copies (compare with `a[w-2]`).
* Trapping rain water in 2-D (heap) or with the bars arriving one by one.
