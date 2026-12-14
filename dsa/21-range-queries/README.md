# 21 · Range Queries

"Sum / min / max / count over `[l, r]`, many times, maybe with updates" is one of the most common
shapes of hard interview problems. The answer is always: **precompute something about blocks of the
array** so each query combines a few blocks instead of scanning. Which structure depends on two
questions: *can the array change?* and *what operation are we combining?*
The runnable companion is [`problems/range-structures.cpp`](problems/range-structures.cpp).

## Beginner intuition

**Analogy: a car's odometer.** To know how far you drove between town 3 and town 7 you do not re-measure
the road; you read the odometer at both towns and subtract. A **prefix sum** array is that odometer:
`P[i]` = total of the first `i` elements, and `sum(l..r) = P[r + 1] - P[l]`.

**Dry run: `a = [3, -1, 4, 1, 5]`.**

| i | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| a[i] | 3 | -1 | 4 | 1 | 5 | |
| P[i] (sum of first i) | 0 | 3 | 2 | 6 | 7 | 12 |

`sum(1..3) = P[4] - P[1] = 7 - 3 = 4` (check: -1 + 4 + 1 = 4). One subtraction, any range.

**When values change** (one update would shift every later odometer reading, O(n)), use a
**Fenwick tree**: each cell stores the sum of a block whose length is the lowest set bit of its index,
so any prefix is the sum of at most log n blocks:

```
index (1-based):   1   2   3   4   5   6   7   8
block covered:    [1] [1-2] [3] [1-4] [5] [5-6] [7] [1-8]
prefix(7) = tree[7] + tree[6] + tree[4]      (7 -> 6 -> 4 -> 0, strip the lowest bit each time)
update(5)  touches tree[5], tree[6], tree[8] (5 -> 6 -> 8, add the lowest bit each time)
```

**Sweep line analogy: a turnstile.** To know the busiest moment in a building, record +1 when someone
enters and -1 when someone leaves, sort the events by time, and keep a running count (LeetCode 732, 218).

## Signals in a problem statement

* "sum / min / max of subarray `[l, r]`" asked **many times** -> prefix sums / sparse table.
* "...and the array is updated in between" -> Fenwick or segment tree.
* "add v to every element in `[l, r]`" -> difference array (offline) or lazy segment tree (online).
* "for each element, count elements to its right that are smaller / satisfy ..." -> Fenwick over
  values (coordinate compression) or merge-sort counting.
* Intervals, bookings, buildings, "maximum overlap" -> sweep line with events, ordered map, multiset.
* Values up to 1e9 but only n of them matter -> coordinate compression or a dynamic segment tree.

## Choosing a structure

| Structure | Build | Query | Update | Supports |
|---|---|---|---|---|
| Prefix sums (1D/2D) | O(n) | O(1) | rebuild O(n) | invertible ops (sum, xor) on static data |
| Difference array | O(n) | after a final O(n) pass | range add O(1) | many range adds, then read everything |
| Sparse table | O(n log n) | O(1) | none | idempotent ops (min, max, gcd) on static data |
| Fenwick tree (BIT) | O(n) | O(log n) | O(log n) | prefix-invertible ops (sum, xor, counts), point update |
| Segment tree | O(n) | O(log n) | O(log n) | any associative op; walk/search on tree |
| Lazy segment tree | O(n) | O(log n) | range O(log n) | range assign/add + range sum/min/max |
| Ordered map sweep | - | O(n) per sweep | O(log n) | sparse coordinates, small number of ops |

## Templates

```cpp
// Fenwick (1-indexed inside)
struct BIT {
    int n; vector<long long> t;
    BIT(int n) : n(n), t(n + 1) {}
    void add(int i, long long v) { for (++i; i <= n; i += i & -i) t[i] += v; }
    long long prefix(int i) { long long s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; } // [0, i)
};

// Iterative segment tree for sums (size 2n, leaves at n..2n-1)
void update(int i, int v) { for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1]; }
int query(int l, int r) {   // [l, r)
    int s = 0;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) { if (l & 1) s += t[l++]; if (r & 1) s += t[--r]; }
    return s;
}

// Coordinate compression
vector<int> xs = vals; sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
int id = lower_bound(xs.begin(), xs.end(), v) - xs.begin();
```

The lazy segment tree, sparse table, 2D prefix sums and difference array are in `range-structures.cpp`.

## Complexity

See the table above. A segment tree array needs `4n` slots in the recursive form (`2n` iterative).
Merge-sort counting (315, 493) is O(n log n) time and O(n) space.

## Common pitfalls

* **Inclusive vs exclusive** ends: be explicit (`[l, r]` vs `[l, r)`) and stick to it.
* Fenwick trees are 1-indexed; `i & -i` with `i = 0` loops forever.
* Sums overflow `int` quickly - use `long long`.
* Lazy propagation: forgetting to push tags before recursing, or to recompute the parent after.
* Sparse table for sums double counts the overlap - only idempotent operations work.
* Sweep ties: decide whether an end at `x` is processed before a start at `x` (half-open intervals:
  ends first for "overlap" counting, but the skyline needs starts first to avoid fake dips).
* Coordinate compression must include every value that is ever queried, not only the inserted ones.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 303 | [Range Sum Query - Immutable](https://leetcode.com/problems/range-sum-query-immutable/) | Easy | [0303-range-sum-query-immutable.cpp](problems/0303-range-sum-query-immutable.cpp) | prefix sums |
| 304 | [Range Sum Query 2D - Immutable](https://leetcode.com/problems/range-sum-query-2d-immutable/) | Medium | [0304-range-sum-query-2d-immutable.cpp](problems/0304-range-sum-query-2d-immutable.cpp) | 2D prefix + inclusion-exclusion |
| 307 | [Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) | Medium | [0307-range-sum-query-mutable.cpp](problems/0307-range-sum-query-mutable.cpp) | Fenwick and iterative segment tree |
| 315 | [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) | Hard | [0315-count-of-smaller-numbers-after-self.cpp](problems/0315-count-of-smaller-numbers-after-self.cpp) | right-to-left BIT over compressed values |
| 493 | [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | Hard | [0493-reverse-pairs.cpp](problems/0493-reverse-pairs.cpp) | merge sort, count across halves |
| 218 | [The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/) | Hard | [0218-the-skyline-problem.cpp](problems/0218-the-skyline-problem.cpp) | sweep edges + multiset max |
| 732 | [My Calendar III](https://leetcode.com/problems/my-calendar-iii/) | Hard | [0732-my-calendar-iii.cpp](problems/0732-my-calendar-iii.cpp) | difference map sweep / dynamic segment tree |
| - | Range structures toolkit | Reference | [range-structures.cpp](problems/range-structures.cpp) | prefix 1D/2D, diff array, BIT, lazy seg tree, sparse table |

## Practice ladder

1. [CSES 1646 - Static Range Sum Queries](https://cses.fi/problemset/task/1646) - prefix sums
2. [LeetCode 1109 - Corporate Flight Bookings](https://leetcode.com/problems/corporate-flight-bookings/) - difference array
3. [CSES 1652 - Forest Queries](https://cses.fi/problemset/task/1652) - 2D prefix sums
4. [CSES 1647 - Static Range Minimum Queries](https://cses.fi/problemset/task/1647) - sparse table
5. [CSES 1648 - Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) - Fenwick tree
6. [CSES 1649 - Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649) - segment tree
7. [CSES 1651 - Range Update Queries](https://cses.fi/problemset/task/1651) - Fenwick on the difference array
8. [Codeforces 339D - Xenia and Bit Operations](https://codeforces.com/problemset/problem/339/D) - segment tree with alternating ops
9. [LeetCode 327 - Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) - merge sort / BIT on prefix sums
10. [CSES 1735 - Range Updates and Sums](https://cses.fi/problemset/task/1735) - lazy segment tree with add and assign

## Interview Q&A

**Q: Fenwick tree or segment tree?**
A: Fenwick when the operation has an inverse (sum, xor, counts) and updates are point updates - it is
shorter and has a smaller constant. Segment tree for min/max/gcd, range updates (lazy), or when you
need to binary search on the tree ("first index where prefix exceeds k").

**Q: Why does `i & -i` give the lowest set bit?**
A: In two's complement `-i = ~i + 1`: the bits above the lowest 1 are flipped relative to `i`, the
lowest 1 and the zeros below it are the same, so AND keeps exactly that one bit.

**Q: What does lazy propagation buy you?**
A: A range update would otherwise touch every leaf in the range (O(n)). With lazy tags a fully covered
node records the pending update and fixes its own aggregate in O(1); children are updated only when a
later operation needs them. Every operation stays O(log n).

**Q: How would you answer range-minimum queries on a static array in O(1)?**
A: Sparse table: `st[k][i] = min(a[i .. i + 2^k - 1])`; answer `min(st[k][l], st[k][r - 2^k + 1])` with
`k = floor(log2(len))`. It works because min is idempotent (overlap does not matter).

**Q: Values go up to 1e9 - how do you index a Fenwick tree by value?**
A: Coordinate compression (sort, unique, `lower_bound`) when all values are known in advance (offline);
otherwise a dynamic/sparse segment tree or an order-statistics tree.

**Q: How would you count inversions?**
A: Merge sort counting (when an element from the right half is taken, all remaining left elements
are larger) or a Fenwick tree over compressed values scanned right to left. Both O(n log n).

**Q: Range add and point query only?**
A: A Fenwick tree over the difference array: range add = two point updates; point value = prefix sum.

**Q: What if the queries come with updates and you can answer offline?**
A: Sort queries (Mo's algorithm for O((n + q) sqrt n)), or process in an order that turns them into
prefix problems; offline often avoids heavier data structures.

## Follow-ups Google likes

* 2D mutable range sums: 2D Fenwick tree (O(log n · log m) per op).
* "k-th smallest in the current set": binary search down a Fenwick tree (`lowerBound` in the toolkit).
* My Calendar I / II / III progression: detect any overlap -> detect triple overlap -> max overlap.
* Skyline with millions of buildings: divide and conquer merge of skylines (like merge sort).
* Range minimum with updates: segment tree; static: sparse table; tree paths: binary lifting / HLD.
