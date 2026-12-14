# 06 · Binary Search

## The pattern

Binary search finds a boundary in a **monotonic** yes/no question. If a predicate `P(x)` is false for
every x up to some point and true from then on (`F F F T T T`), you can find the first `T` with
O(log n) evaluations by always testing the middle of the remaining range and discarding the half that
cannot contain the boundary.

The array doesn't have to be sorted, and there doesn't even have to be an array:

1. **Classic:** first index with `a[i] >= target` in a sorted array (`lower_bound`).
2. **Modified arrays:** rotated arrays, a flattened 2-D matrix, "peak" problems: find a property that is
   still monotonic.
3. **Binary search on the answer:** the answer is a number (speed, capacity, time, distance), and
   "can we do it with value x?" is monotonic in x. Search the smallest x that works.
4. **Partition search:** Median of Two Sorted Arrays searches a split point.

## Beginner intuition

The number-guessing game: "I'm thinking of a number from 1 to 100." Guess 50; told "higher"; guess 75;
told "lower"; guess 62 … Each answer throws away half of the remaining numbers, so 7 guesses always
suffice for 100 numbers, and only 30 for a billion. All you need is that "higher/lower" answers are
consistent, i.e. the question is monotonic.

**Dry run: first index with value ≥ 8 in `[5, 7, 7, 8, 8, 10]`** (the lower_bound template below).
`[lo, hi)` is the range that still might contain the answer; `hi = 6` (one past the end) means "not found".

| step | lo | hi | mid | a[mid] | a[mid] < 8 ? | action |
|---|---|---|---|---|---|---|
| 1 | 0 | 6 | 3 | 8 | no | hi = 3 (mid may be the answer) |
| 2 | 0 | 3 | 1 | 7 | yes | lo = 2 (mid and left are too small) |
| 3 | 2 | 3 | 2 | 7 | yes | lo = 3 |
| end | 3 | 3 | – | – | – | lo == hi: answer index 3 |

**Dry run: binary search on the answer, Koko with piles `[3, 6, 7, 11]` and h = 8.** Speeds range over
[1, 11]. "Fast enough" means total hours `Σ ceil(p / k) ≤ 8`.

| lo | hi | mid k | hours at k | fast enough? | action |
|---|---|---|---|---|---|
| 1 | 11 | 6 | 1+1+2+2 = 6 | yes | hi = 6 |
| 1 | 6 | 3 | 1+2+3+4 = 10 | no | lo = 4 |
| 4 | 6 | 5 | 1+2+2+3 = 8 | yes | hi = 5 |
| 4 | 5 | 4 | 1+2+2+3 = 8 | yes | hi = 4 |
| 4 | 4 | – | – | – | answer 4 |

## Signals in the problem statement

* Sorted (or rotated sorted) input and a target / boundary to find; "O(log n)" in the statement.
* "Minimum possible maximum", "maximum possible minimum", "smallest speed / capacity / time such that …".
* A feasibility check that is easy to write once the answer is fixed (greedy simulation in O(n)).
* Huge answer ranges (up to 10⁹ or 10¹⁸) with modest n.
* "Find the k-th smallest" in a structured space (sorted matrix, pair distances, multiplication table).
* Timestamped data appended in order ("latest value at or before time t").

## Template 1: lower_bound style (half-open range, invariant-driven)

```cpp
// Returns the FIRST index in [0, n] where pred(i) is true; n if none.
// Requirement: pred is monotonic over indices: false ... false true ... true.
// Invariant: everything left of lo is false, everything at or right of hi is true.
int lo = 0, hi = n;
while (lo < hi) {                     // the range [lo, hi) still has candidates
    int mid = lo + (hi - lo) / 2;     // lo <= mid < hi, never overflows
    if (pred(mid)) hi = mid;          // mid is true: answer is mid or to its left
    else lo = mid + 1;                // mid is false: answer is strictly to its right
}
return lo;                            // lo == hi == first true

// lower_bound(x): pred(i) = a[i] >= x      upper_bound(x): pred(i) = a[i] > x
// last index with a[i] <= x  = upper_bound(x) - 1
// "is x present?"           = lo < n && a[lo] == x
```

Why it terminates: `mid < hi`, so `hi = mid` strictly shrinks the range, and `lo = mid + 1` strictly
grows `lo`. Why it's correct: the invariant holds at the start (nothing checked yet) and after each
step, and when `lo == hi` the boundary is pinned.

## Template 2: binary search on the answer

```cpp
// Smallest x in [lo, hi] for which feasible(x) is true. feasible must be monotonic:
// if x works, every larger x works. Choose hi so that feasible(hi) is definitely true.
auto feasible = [&](long long x) -> bool { /* greedy check, usually O(n) */ };
long long lo = MIN_POSSIBLE, hi = MAX_POSSIBLE;
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (feasible(mid)) hi = mid;      // mid works: try smaller
    else lo = mid + 1;                // mid fails: need larger
}
return lo;

// For "LARGEST x that works" (feasible is true ... true false ... false), round mid UP
// to avoid an infinite loop when hi = lo + 1:
//     long long mid = lo + (hi - lo + 1) / 2;
//     if (feasible(mid)) lo = mid; else hi = mid - 1;
```

## Complexity

O(log n) iterations for array search. Binary search on the answer: O(log(range) × cost of check),
e.g. O(n log(max)) for Koko and shipping. Space O(1).

## Common pitfalls

* `(lo + hi) / 2` overflows when both are near `INT_MAX`; use `lo + (hi - lo) / 2`.
* Infinite loop: `lo = mid` together with `mid = lo + (hi - lo) / 2` (rounds down) never advances when
  `hi = lo + 1`. Round up in that case, or use the template above.
* Mixing conventions: closed `[lo, hi]` with `while (lo <= hi)` and `hi = mid - 1`, or half-open
  `[lo, hi)` with `while (lo < hi)` and `hi = mid`. Pick one and keep it.
* Predicate that is not actually monotonic (e.g. rotated array compared against `nums[lo]`).
* Search space too small (Koko's lower bound is 1, shipping's is `max(weights)`), or too big so that
  the check overflows (use `long long` in the check).
* Floating-point answers: loop a fixed number of times (e.g. 100) instead of comparing doubles.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 704 | [Binary Search](https://leetcode.com/problems/binary-search/) | Easy | [0704-binary-search.cpp](problems/0704-binary-search.cpp) | lower_bound, then check equality |
| 74 | [Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/) | Medium | [0074-search-a-2d-matrix.cpp](problems/0074-search-a-2d-matrix.cpp) | treat as one sorted array: `(i / n, i % n)` |
| 875 | [Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) | Medium | [0875-koko-eating-bananas.cpp](problems/0875-koko-eating-bananas.cpp) | search the speed; hours = Σ ceil(p/k) |
| 153 | [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) | Medium | [0153-find-minimum-in-rotated-sorted-array.cpp](problems/0153-find-minimum-in-rotated-sorted-array.cpp) | compare mid with the right end |
| 33 | [Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | Medium | [0033-search-in-rotated-sorted-array.cpp](problems/0033-search-in-rotated-sorted-array.cpp) | one half is always sorted; range-check it |
| 4 | [Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | Hard | [0004-median-of-two-sorted-arrays.cpp](problems/0004-median-of-two-sorted-arrays.cpp) | binary search the split in the smaller array |
| 981 | [Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) | Medium | [0981-time-based-key-value-store.cpp](problems/0981-time-based-key-value-store.cpp) | appended timestamps are sorted; upper_bound − 1 |
| 1011 | [Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) | Medium | [1011-capacity-to-ship-packages-within-d-days.cpp](problems/1011-capacity-to-ship-packages-within-d-days.cpp) | search capacity in [max, sum], greedy day count |
| 34 | [Find First and Last Position of Element in Sorted Array](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) | Medium | [0034-find-first-and-last-position-of-element-in-sorted-array.cpp](problems/0034-find-first-and-last-position-of-element-in-sorted-array.cpp) | lower_bound and upper_bound − 1 |

## Practice ladder

1. [LeetCode 35 – Search Insert Position](https://leetcode.com/problems/search-insert-position/) – lower_bound itself.
2. [LeetCode 69 – Sqrt(x)](https://leetcode.com/problems/sqrtx/) – largest x with x² ≤ n (round mid up).
3. [LeetCode 162 – Find Peak Element](https://leetcode.com/problems/find-peak-element/) – binary search without a sorted array.
4. [Codeforces 702C – Cellular Network](https://codeforces.com/problemset/problem/702/C) – lower_bound per city.
5. [CSES 1620 – Factory Machines](https://cses.fi/problemset/task/1620) – binary search the time (watch overflow).
6. [CSES 1085 – Array Division](https://cses.fi/problemset/task/1085) – same shape as LC 1011.
7. [Codeforces 1201C – Maximum Median](https://codeforces.com/problemset/problem/1201/C) – binary search the median value.
8. [LeetCode 410 – Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/) – minimize the maximum part.
9. [LeetCode 1482 – Minimum Number of Days to Make m Bouquets](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/) – binary search on days.
10. [LeetCode 378 – Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/) – binary search on the value, count with a staircase walk.

## Interview Q&A

1. **What exactly must be true for binary search to work?**
   A monotonic predicate over the search space: once it becomes true it stays true (or the mirror). The
   data doesn't need to be sorted as long as that holds (rotated arrays, peak finding, answer spaces).

2. **How do you avoid infinite loops and off-by-one errors?**
   Write down the invariant ("left of lo is false, at or right of hi is true") and make sure every
   branch strictly shrinks the range. With `lo = mid`, compute mid rounding up.

3. **Why `lo + (hi - lo) / 2` instead of `(lo + hi) / 2`?**
   `lo + hi` can exceed `INT_MAX` (the famous 2006 bug in Java's `Arrays.binarySearch`). The difference
   form stays within `[lo, hi]`.

4. **Binary search on the answer: how do you choose the bounds and prove monotonicity?**
   Lower bound: the smallest value that could possibly work (e.g. the heaviest package). Upper bound: a
   value that always works (sum of weights). Monotonic because any solution for x is also a solution for
   x+1 (a bigger ship can follow the same plan).

5. **Search in a rotated array with duplicates (LC 81): what changes?**
   When `nums[lo] == nums[mid] == nums[hi]` you can't tell which half is sorted, so shrink both ends by
   one. Worst case becomes O(n) (e.g. all equal except one).

6. **Median of two sorted arrays: why search the smaller array, and what is the complexity?**
   So that `j = half - i` is always a valid index in the larger array. Complexity O(log(min(m, n))).
   The k-th smallest of two arrays generalizes it (discard k/2 elements each step).

7. **What if the sorted data is on disk or is a stream of unknown length?**
   Unknown length: exponential search (probe 1, 2, 4, … until past the target, then binary search),
   O(log p) where p is the position. On disk: a B-tree, which is a many-way binary search that
   minimizes disk reads.

8. **How would you implement Time Map if timestamps were not increasing?**
   Use a `map<int, string>` per key (balanced BST) and `upper_bound`. Inserts become O(log k).

9. **Ternary search: when do you need it instead?**
   For a unimodal function (strictly increases then decreases) on reals. On integers you can often
   binary search the predicate `f(x) < f(x+1)` instead.

## Follow-ups Google likes

* Count occurrences of a value (upper_bound − lower_bound).
* Search in an infinite or unknown-size sorted array (exponential search).
* Find the k-th smallest in two arrays / in a sorted matrix / among pair distances.
* Minimize the maximum or maximize the minimum (aggressive cows, split array, router placement).
* Real-valued answers (sqrt to 6 decimals, minimum time with fractions) with a fixed iteration count.
* Peak finding in 1-D and 2-D.
