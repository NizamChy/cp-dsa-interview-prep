# 10 · Heaps and priority queues

A **binary heap** is a complete binary tree stored in an array where every parent is ≤ its
children (min-heap) or ≥ them (max-heap). It gives the current minimum/maximum in O(1) and
insert / remove-top in O(log n). In C++ it is `std::priority_queue` (a **max-heap by default**).

## Beginner intuition

Picture a hospital emergency room. Patients do not get treated in arrival order; the nurse always
calls the **most urgent** patient next. New patients arrive at any time and slot in according to
urgency. The nurse never needs the full ranking of everyone, only "who is most urgent right now".
A priority queue is exactly that waiting room: cheap to add someone, cheap to call the top person,
and it never wastes time fully sorting everybody.

**Dry run: "k-th largest in a stream" with k = 3, using a min-heap of size 3**

Stream: `4, 5, 8, 2, 3, 10`

| Step | Add | Heap after push (min first) | Size > 3? pop min | Heap kept    | Top = 3rd largest |
|------|-----|-----------------------------|-------------------|--------------|-------------------|
| 1    | 4   | [4]                         | no                | [4]          | (fewer than 3)    |
| 2    | 5   | [4, 5]                      | no                | [4, 5]       | (fewer than 3)    |
| 3    | 8   | [4, 5, 8]                   | no                | [4, 5, 8]    | 4                 |
| 4    | 2   | [2, 4, 5, 8]                | pop 2             | [4, 5, 8]    | 4                 |
| 5    | 3   | [3, 4, 5, 8]                | pop 3             | [4, 5, 8]    | 4                 |
| 6    | 10  | [4, 5, 8, 10]               | pop 4             | [5, 8, 10]   | 5                 |

The heap only ever holds the 3 biggest values; its smallest one is the answer.

Inside the array the heap for `[2, 4, 5, 8]` looks like this (children of index i are 2i+1, 2i+2):

```
index:  0  1  2  3          2
value: [2, 4, 5, 8]        / \
                          4   5
                         /
                        8
```

## Signals in the problem statement

- "k-th largest / smallest", "top k", "k closest", "k most frequent".
- "stream", "online", "keep receiving numbers": maintain a heap instead of re-sorting.
- "merge k sorted …": k-way merge with a heap of current heads.
- "median" of a changing set: two heaps.
- Greedy "always pick the cheapest/biggest available": scheduling, IPO, meeting rooms, Dijkstra.
- Constraints where n log n is fine but n² is not, and only the extreme element matters each step.

## Templates

```cpp
priority_queue<int> maxHeap;                                  // largest on top
priority_queue<int, vector<int>, greater<int>> minHeap;       // smallest on top
priority_queue<pair<int,int>> pq;                             // compares .first, then .second

// Custom comparator: return true if a should be BELOW b (i.e. "a has lower priority").
auto cmp = [](const Node* a, const Node* b) { return a->val > b->val; };   // min-heap by val
priority_queue<Node*, vector<Node*>, decltype(cmp)> pq(cmp);

// Heapify an existing array in O(n):
priority_queue<int> pq(v.begin(), v.end());
// or in place: make_heap / push_heap / pop_heap on a vector.
```

### Top-k (keep the k best in a heap of the OPPOSITE kind)

```cpp
// k largest -> min-heap of size k; its top is the k-th largest.
priority_queue<int, vector<int>, greater<int>> pq;
for (int x : a) { pq.push(x); if ((int)pq.size() > k) pq.pop(); }
```

### Two heaps (running median)

```cpp
priority_queue<int> lo;                              // lower half, max on top
priority_queue<int, vector<int>, greater<int>> hi;   // upper half, min on top
void add(int x) { lo.push(x); hi.push(lo.top()); lo.pop(); if (hi.size() > lo.size()) { lo.push(hi.top()); hi.pop(); } }
double median() { return lo.size() > hi.size() ? lo.top() : (lo.top() + (double)hi.top()) / 2; }
```

### K-way merge

```cpp
// Seed with the first element of each list; pop the smallest, push its successor.
priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;  // (value, list, index)
```

### Quickselect (the O(n) average alternative for a single k-th query)

Partition around a random pivot, recurse into the one side that contains index `n - k`.
See [0215](problems/0215-kth-largest-element-in-an-array.cpp) for a three-way version. `std::nth_element` does this for you.

## Complexity

| Operation | Binary heap |
|---|---|
| top | O(1) |
| push / pop | O(log n) |
| build from n items | O(n) (bottom-up heapify) |
| top-k over n items | O(n log k) time, O(k) space |
| search / delete arbitrary item | O(n) — not supported by `priority_queue`; use `set` or lazy deletion |

## Common pitfalls

- `priority_queue` is a **max-heap**; `greater<>` makes it a min-heap. The comparator semantics are
  reversed from `sort` (with `greater`, the smallest ends up on top).
- Calling `top()`/`pop()` on an empty heap is undefined behaviour.
- No decrease-key: push a new entry and skip stale ones when popped ("lazy deletion"), as in Dijkstra.
- For "k largest", use a min-heap of size k, not a max-heap of everything.
- Median of two ints: average in `double`, and avoid `int` overflow in `a + b`.
- Sorting by distance: compare squared distances in `long long`; skip `sqrt`.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 703 | [Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/) | Easy | [0703](problems/0703-kth-largest-element-in-a-stream.cpp) | Min-heap of size k |
| 1046 | [Last Stone Weight](https://leetcode.com/problems/last-stone-weight/) | Easy | [1046](problems/1046-last-stone-weight.cpp) | Max-heap simulation |
| 973 | [K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) | Medium | [0973](problems/0973-k-closest-points-to-origin.cpp) | Max-heap of size k / nth_element |
| 215 | [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) | Medium | [0215](problems/0215-kth-largest-element-in-an-array.cpp) | Heap O(n log k) and 3-way quickselect O(n) |
| 621 | [Task Scheduler](https://leetcode.com/problems/task-scheduler/) | Medium | [0621](problems/0621-task-scheduler.cpp) | Most-frequent-first; formula (f-1)(n+1)+m |
| 355 | [Design Twitter](https://leetcode.com/problems/design-twitter/) | Medium | [0355](problems/0355-design-twitter.cpp) | k-way merge of per-user timelines |
| 295 | [Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | Hard | [0295](problems/0295-find-median-from-data-stream.cpp) | Two heaps, balanced halves |
| 23 | [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | Hard | [0023](problems/0023-merge-k-sorted-lists.cpp) | Heap of current heads |
| 502 | [IPO](https://leetcode.com/problems/ipo/) | Hard | [0502](problems/0502-ipo.cpp) | Unlock by capital (sorted), pick max profit (heap) |

## Practice ladder

1. [LeetCode 347 – Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)
2. [LeetCode 378 – Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)
3. [LeetCode 767 – Reorganize String](https://leetcode.com/problems/reorganize-string/)
4. [LeetCode 1642 – Furthest Building You Can Reach](https://leetcode.com/problems/furthest-building-you-can-reach/)
5. [CSES 1164 – Room Allocation](https://cses.fi/problemset/task/1164)
6. [Codeforces 1526C2 – Potions (Hard Version)](https://codeforces.com/problemset/problem/1526/C2) (greedy with "regret" heap)
7. [LeetCode 871 – Minimum Number of Refueling Stops](https://leetcode.com/problems/minimum-number-of-refueling-stops/)
8. [LeetCode 480 – Sliding Window Median](https://leetcode.com/problems/sliding-window-median/) (two heaps + lazy deletion)

## Interview Q&A

**Q1. How is a binary heap stored, and why is it O(log n)?**
As an array: children of index i are 2i+1 and 2i+2, parent is (i−1)/2. It is a complete tree, so its
height is ⌊log2 n⌋; push sifts up and pop sifts down along one root-to-leaf path.

**Q2. Why is building a heap O(n), not O(n log n)?**
Bottom-up heapify sifts down from the last internal node. Most nodes are near the bottom and sift
only a few levels: the sum Σ (nodes at height h) · h = O(n).

**Q3. Heap vs sorting vs quickselect for the k-th largest?**
Sort: O(n log n), simplest. Heap of size k: O(n log k), O(k) memory, works on streams. Quickselect:
O(n) average, O(n²) worst (random pivot / median-of-medians fixes it), needs the whole array and
mutates it. For a single query on a big in-memory array, quickselect; for streams or small k, a heap.

**Q4. How do you delete or update an arbitrary element in a priority queue?**
`std::priority_queue` cannot. Options: lazy deletion (mark it and skip it when it surfaces), keep a
second "to-delete" heap, use `std::set`/`multiset` (O(log n) erase, also gives min and max), or an
indexed heap that tracks each key's position.

**Q5. Two heaps for the median: what invariants do you maintain?**
Every element of the max-heap ≤ every element of the min-heap, and sizes differ by at most one
(lower half larger by one when the count is odd). Median is one top, or the average of both.

**Q6. What if 99% of the numbers are in [0, 100]?**
Keep a count array for that range and heaps (or counters) only for outliers; the median is found by
walking 101 buckets, O(1) per query in practice.

**Q7. How would you merge k sorted files that do not fit in memory?**
External k-way merge: read a buffered block from each file, a heap of the k current heads, write
output in blocks. O(N log k) comparisons and each byte is read and written once.

**Q8. Is the Task Scheduler greedy (most frequent first) really optimal?**
Yes. The top-frequency task needs (f−1) gaps of n; running it as early as possible creates frames
of length n+1, and any other order can only leave more idle slots. Lower bound (f−1)(n+1)+m is
achieved, or there is no idling and the answer is the task count.

**Q9. Why is the IPO greedy correct?**
Capital never decreases, so the set of affordable projects only grows. Taking the most profitable
affordable project now yields the largest capital, which keeps every future option available.

## Follow-ups Google likes

- Top-k over a distributed stream: per-machine top-k, then merge; for frequencies, Count-Min Sketch + heap.
- Sliding-window k-th / median: two multisets, or heaps with lazy deletion.
- k-th smallest pair sum / sorted matrix: heap over a frontier of candidates, or binary search on the value.
- Real-time scheduling with deadlines: heap ordered by deadline (EDF) or by remaining time.
- Implement the heap yourself (sift up / sift down) without `priority_queue`.
