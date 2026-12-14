# 02 · Arrays and Hashing

## The pattern

Trade memory for time. A hash map or hash set answers "have I seen X?" or "how many times?" in O(1)
average, which turns the O(n²) "compare every pair" brute force into a single O(n) pass. Close cousins
live here too: **prefix sums** (a range sum becomes a difference of two prefixes), **counting arrays**
(a fixed alphabet makes a 26-slot array beat any hash map), **bucket sort** (values bounded by n), and
**using the array itself as the hash table** when O(1) extra space is required.

## Beginner intuition

Picture a party where you need to find two guests whose ages add up to 50. The slow way is to
introduce every guest to every other guest (n² introductions). The fast way: stand at the door with a
notebook. For each guest who arrives, ask "is somebody already inside whose age is 50 minus yours?"
by checking the notebook, then write this guest down. One look per guest. The notebook is a **hash
map**: it answers "have I seen this value?" in about one step, no matter how long the list is.

**Dry run: Two Sum on `[2, 7, 11, 15]`, target 9.**

| step i | nums[i] | need = 9 - nums[i] | notebook before (value → index) | found? | notebook after |
|---|---|---|---|---|---|
| 0 | 2 | 7 | { } | no | {2→0} |
| 1 | 7 | 2 | {2→0} | **yes, index 0** | return [0, 1] |

**Dry run: prefix sums for "count slices summing to k" on `[1, 2, 3]`, k = 3.** A prefix is the running
total. A slice from i to j sums to `prefix_j - prefix_before_i`, so we need an earlier prefix equal to
`prefix - k`:

| x | prefix | look for prefix - 3 | count of that prefix seen | answer | prefixes seen after |
|---|---|---|---|---|---|
| (start) | 0 | – | – | 0 | {0:1} |
| 1 | 1 | -2 | 0 | 0 | {0:1, 1:1} |
| 2 | 3 | 0 | 1 (slice [1,2]) | 1 | {0:1, 1:1, 3:1} |
| 3 | 6 | 3 | 1 (slice [3]) | 2 | {0:1, 1:1, 3:1, 6:1} |

## Signals in the problem statement

* "Find a pair / complement / two items that sum to …" in an **unsorted** array.
* "Group", "anagram", "duplicate", "frequency", "most common", "first unique".
* "Count subarrays with sum / xor equal to k" (prefix sum + hash map, especially with negatives).
* "In O(n)" for something that sorting would solve in O(n log n).
* "Without extra space" plus "values in range [1, n]" → index-as-hash / cyclic sort.
* "Without division", "except self", "range sum" → prefix and suffix arrays.

## Template

```cpp
// 1. One-pass "seen" map: look up the complement BEFORE inserting the current item.
unordered_map<int, int> seen;              // value -> index (or count)
for (int i = 0; i < n; i++) {
    if (auto it = seen.find(target - a[i]); it != seen.end()) { /* pair (it->second, i) */ }
    seen[a[i]] = i;
}

// 2. Prefix sum + hash map: count slices with sum == k (works with negatives).
unordered_map<long long, int> cnt{{0, 1}}; // the empty prefix
long long pre = 0; int ans = 0;
for (int x : a) { pre += x; if (auto it = cnt.find(pre - k); it != cnt.end()) ans += it->second; cnt[pre]++; }

// 3. Canonical key for grouping.
string key(26, 0); for (char c : w) key[c - 'a']++;   // or: string key = w; sort(key.begin(), key.end());
groups[key].push_back(w);

// 4. Bucket by frequency (frequency <= n).
vector<vector<int>> bucket(n + 1); for (auto& [v, f] : freq) bucket[f].push_back(v);
```

## Complexity

Hash-map solutions are O(n) **average** time and O(n) space. Worst case is O(n²) if keys collide
(see Q&A). Counting arrays are O(n + alphabet). Prefix sums are O(n) build, O(1) per range query.

## Common pitfalls

* Inserting before looking up, which lets an element pair with itself.
* `map[key]` in a condition inserts the key. Use `find` or `count` to test membership.
* `int` overflow in prefix sums: use `long long`.
* Iterating the original array instead of the set (128): duplicates can make "start of run" checks quadratic.
* Unordered outputs (49, 347): tests must sort before comparing.
* Sliding window does **not** work for "sum equals k" when values can be negative; prefix sums do.
* Hash of `pair` doesn't exist in `std`: write one or encode the pair as a 64-bit integer.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 1 | [Two Sum](https://leetcode.com/problems/two-sum/) | Easy | [0001-two-sum.cpp](problems/0001-two-sum.cpp) | value → index map, look up `target - x` before inserting |
| 49 | [Group Anagrams](https://leetcode.com/problems/group-anagrams/) | Medium | [0049-group-anagrams.cpp](problems/0049-group-anagrams.cpp) | letter-count signature as hash key |
| 128 | [Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Medium | [0128-longest-consecutive-sequence.cpp](problems/0128-longest-consecutive-sequence.cpp) | only start counting where `x-1` is absent |
| 238 | [Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/) | Medium | [0238-product-of-array-except-self.cpp](problems/0238-product-of-array-except-self.cpp) | prefix product in the output, suffix product in one variable |
| 347 | [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | [0347-top-k-frequent-elements.cpp](problems/0347-top-k-frequent-elements.cpp) | bucket sort by frequency, O(n) |
| 36 | [Valid Sudoku](https://leetcode.com/problems/valid-sudoku/) | Medium | [0036-valid-sudoku.cpp](problems/0036-valid-sudoku.cpp) | bitmask per row, column, box; box = `(r/3)*3 + c/3` |
| 560 | [Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) | Medium | [0560-subarray-sum-equals-k.cpp](problems/0560-subarray-sum-equals-k.cpp) | count earlier prefixes equal to `prefix - k` |
| 41 | [First Missing Positive](https://leetcode.com/problems/first-missing-positive/) | Hard | [0041-first-missing-positive.cpp](problems/0041-first-missing-positive.cpp) | cyclic sort: put value v at index v-1 |
| 53 | [Maximum Subarray](https://leetcode.com/problems/maximum-subarray/) | Medium | [0053-maximum-subarray.cpp](problems/0053-maximum-subarray.cpp) | Kadane: extend or restart |
| 48 | [Rotate Image](https://leetcode.com/problems/rotate-image/) | Medium | [0048-rotate-image.cpp](problems/0048-rotate-image.cpp) | transpose, then reverse each row |

(LeetCode 271 *Encode and Decode Strings* is premium, so it is skipped. Its idea: prefix every string
with its length and a delimiter, e.g. `5#hello`, so any character can appear inside.)

## Practice ladder

1. [LeetCode 217 – Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) – hash set warm-up.
2. [LeetCode 242 – Valid Anagram](https://leetcode.com/problems/valid-anagram/) – 26-slot counting array.
3. [CSES 1640 – Sum of Two Values](https://cses.fi/problemset/task/1640) – Two Sum with large input.
4. [Codeforces 313B – Ilya and Queries](https://codeforces.com/problemset/problem/313/B) – prefix sums for range queries.
5. [CSES 1643 – Maximum Subarray Sum](https://cses.fi/problemset/task/1643) – Kadane with `long long`.
6. [Codeforces 1520D – Same Differences](https://codeforces.com/problemset/problem/1520/D) – rewrite the condition as a key, count equal keys.
7. [CSES 1661 – Subarray Sums II](https://cses.fi/problemset/task/1661) – exactly LeetCode 560 with negatives.
8. [CSES 1662 – Subarray Divisibility](https://cses.fi/problemset/task/1662) – prefix sums modulo n (watch negative `%`).
9. [Codeforces 466C – Number of Ways](https://codeforces.com/problemset/problem/466/C) – split into three equal-sum parts with prefix counts.

## Interview Q&A

1. **Why is `unordered_map` O(1) average but O(n) worst case?**
   Keys are hashed to buckets. If many keys hash to the same bucket (poor hash, or adversarial input:
   GCC's `std::hash<int>` is the identity, so multiples of the bucket count all collide), each lookup
   walks a chain of length up to n. Mitigate with a randomized hash (splitmix64 + random seed),
   `reserve`, or an ordered `map` for a guaranteed O(log n).

2. **Two Sum: what if the array is sorted, or you must use O(1) space?**
   Sorted → two pointers from both ends, O(n) time, O(1) space. Unsorted with O(1) space → sort
   (losing original indices unless you sort index pairs) then two pointers, O(n log n).

3. **Two Sum: what if it is called many times on the same array, or the data is a stream?**
   Design trade-off: store a frequency map so `add` is O(1) and `find` is O(n), or precompute all pair
   sums so `find` is O(1) and `add` is O(n). Pick based on the read/write ratio.

4. **Why doesn't a sliding window solve Subarray Sum Equals K?**
   Shrinking the window only reduces the sum when all values are non-negative. With negatives the sum
   is not monotonic in the window size, so there is no rule for when to shrink. Prefix sums + hash map
   don't need monotonicity.

5. **How would you find the top-k frequent items in a stream too large for memory?**
   Exact answers need all counts. Approximate: Count-Min Sketch for counts plus a size-k min-heap of
   candidates, or the Misra-Gries / Space-Saving algorithm with k counters. Distributed: count per shard
   (map-reduce), then merge the per-shard top lists (careful: per-shard top-k is not exact without
   sending more candidates).

6. **Sorted key vs count key for anagrams: which is better?**
   Count key is O(k) per word versus O(k log k) for sorting, but has a fixed 26-slot (or larger for
   Unicode) cost. For short words and big alphabets the sorted key is simpler and fine.

7. **First Missing Positive: why is the swap loop O(n) even though it is a nested loop?**
   Each swap puts one value into its final slot, where it is never moved again, so there are at most
   n swaps in total across all iterations (amortized argument).

8. **How do you detect duplicates within distance k, or duplicates in a huge file?**
   Within distance k: a sliding hash set of the last k items. Huge file: external sort then a linear
   scan, or hash-partition into files that fit in memory and dedupe each one. A Bloom filter gives a
   memory-cheap "probably seen" test with false positives.

9. **Kadane: how do you return the actual subarray?**
   Track the start index whenever you restart (`nums[i] > cur + nums[i]`), and save `(start, i)` when
   `best` improves.

## Follow-ups Google likes

* Return the indices, not just the count/length.
* Do it in O(1) extra space (use the input array, sign-marking, cyclic sort).
* Data arrives as a stream / doesn't fit in memory (heaps, sketches, external sort).
* Distributed version across many machines (shard by key hash, combine).
* 2-D version: maximum-sum submatrix (Kadane over column pairs, O(n³)), 2-D prefix sums.
* Rotate counter-clockwise, or by an arbitrary multiple of 90°.
* Valid Sudoku → solve the Sudoku (backtracking with the same bitmasks).
