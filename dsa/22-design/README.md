# 22 · Design a Data Structure

"Design X with operations A, B, C in O(1)" questions (LRU cache, browser history, snapshot array...)
test whether you can **combine basic containers so that each one covers the weakness of another**,
state the invariants that keep them in sync, and talk through trade-offs. They are about API thinking
as much as algorithms - and they are among Google's most frequent coding questions.

## Beginner intuition

**Analogy: a coat-check desk.** Coats hang on a rail in the order people arrived (a linked list:
easy to take one out of the middle and hang it at the front). The attendant gives you a numbered ticket
that points straight at your coat's hanger (a hash map from key to list node). With both, "find my coat"
and "move it to the front" are instant. When the rail is full, the coat at the far end - the one
untouched for the longest time - goes to storage. That is exactly an **LRU cache**.

**Dry run: LRU cache with capacity 2.** The list is shown most-recent-first; the map always points at
the same nodes.

| operation | list after (front -> back) | returns | why |
|---|---|---|---|
| put(1, 1) | (1,1) | - | insert at front |
| put(2, 2) | (2,2) (1,1) | - | insert at front |
| get(1) | (1,1) (2,2) | 1 | found via map, spliced to front |
| put(3, 3) | (3,3) (1,1) | - | full: evict back (2), insert 3 |
| get(2) | (3,3) (1,1) | -1 | 2 was evicted |
| put(4, 4) | (4,4) (3,3) | - | full: evict back (1) |
| get(3) | (3,3) (4,4) | 3 | moved to front |

Every step touches one map entry and a constant number of list pointers: O(1).

## How to approach a design question

1. **Pin down the API and semantics.** Signatures, return values for missing keys, what counts as a
   "use", duplicates, capacity 0, ordering ties. Write the class skeleton first.
2. **Ask for the operation mix and sizes.** "How many calls? Which operation is hot?" decides the trade-off.
3. **Pick a container per required operation**, then combine:
   * find by key -> hash map; ordered/sorted access -> balanced BST (`map`, `set`) or heap;
   * O(1) delete from the middle + order -> doubly linked list (+ map to its nodes);
   * O(1) random access / uniform random -> vector (+ map to indices, swap-with-last delete);
   * history / versions -> per-key vector of (version, value) + binary search;
   * sliding time window -> queue / deque.
4. **State the invariants** ("map[k] always points at k's node", "minFreq is the smallest non-empty
   bucket") and check every method preserves them.
5. **Walk through an example** and the edge cases, then give the complexity of each method.
6. **Discuss follow-ups**: concurrency, memory limits, persistence, distribution.

## Signals in a problem statement

* "implement a class", "design a system that supports...", "each call in O(1) / O(log n)".
* "least recently / least frequently used", "evict" -> list + map (LRU), frequency buckets (LFU).
* "random element in O(1)" -> vector + index map.
* "at time t", "snapshot", "version", "history" -> append-only versions + binary search.
* "iterator", "next / hasNext", "peek" -> lazy evaluation with an explicit stack or a one-element buffer.
* "average / count / sum so far" -> keep running aggregates instead of raw data.

## Reusable building blocks (C++)

```cpp
// O(1) LRU core
list<pair<int,int>> items;                                   // front = most recent
unordered_map<int, list<pair<int,int>>::iterator> where;
items.splice(items.begin(), items, where[k]);                // move to front, iterator stays valid

// O(1) delete from an unordered array
int i = idx[x], last = a.back(); a[i] = last; idx[last] = i; a.pop_back(); idx.erase(x);

// Versioned value lookup
auto it = upper_bound(h.begin(), h.end(), make_pair(version, INT_MAX)); --it;   // last <= version
```

## Complexity

Each design states per-method costs. Hash-based ones are **average** O(1) (worst case O(n) under
adversarial collisions); `std::map`-based ones are O(log n) worst case.

## Common pitfalls

* Invalidated iterators/references: `vector` reallocation invalidates everything; `std::list` and
  node-based `unordered_map` keep element references valid (rehash invalidates map *iterators* only).
* Forgetting that "update an existing key" also counts as a use (LRU / LFU).
* Updating the map **after** erasing the element you still needed (swap-with-last delete, eviction).
* Off-by-one in time windows (inclusive / exclusive).
* Integer division when an average is expected.
* Doing heavy work in `next()` instead of `hasNext()` for lazy iterators (empty nested lists).

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 146 | [LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | [0146-lru-cache.cpp](problems/0146-lru-cache.cpp) | list + map of iterators, splice |
| 460 | [LFU Cache](https://leetcode.com/problems/lfu-cache/) | Hard | [0460-lfu-cache.cpp](problems/0460-lfu-cache.cpp) | LRU list per frequency + minFreq |
| 706 | [Design HashMap](https://leetcode.com/problems/design-hashmap/) | Easy | [0706-design-hashmap.cpp](problems/0706-design-hashmap.cpp) | separate chaining, prime buckets |
| 380 | [Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/) | Medium | [0380-insert-delete-getrandom-o1.cpp](problems/0380-insert-delete-getrandom-o1.cpp) | vector + index map, swap with last |
| 933 | [Number of Recent Calls](https://leetcode.com/problems/number-of-recent-calls/) | Easy | [0933-number-of-recent-calls.cpp](problems/0933-number-of-recent-calls.cpp) | queue as a time window |
| 1472 | [Design Browser History](https://leetcode.com/problems/design-browser-history/) | Medium | [1472-design-browser-history.cpp](problems/1472-design-browser-history.cpp) | vector + cursor + logical end |
| 341 | [Flatten Nested List Iterator](https://leetcode.com/problems/flatten-nested-list-iterator/) | Medium | [0341-flatten-nested-list-iterator.cpp](problems/0341-flatten-nested-list-iterator.cpp) | stack of iterator ranges, lazy hasNext |
| 284 | [Peeking Iterator](https://leetcode.com/problems/peeking-iterator/) | Medium | [0284-peeking-iterator.cpp](problems/0284-peeking-iterator.cpp) | one-element lookahead buffer |
| 1146 | [Snapshot Array](https://leetcode.com/problems/snapshot-array/) | Medium | [1146-snapshot-array.cpp](problems/1146-snapshot-array.cpp) | per-index history + upper_bound |
| 1396 | [Design Underground System](https://leetcode.com/problems/design-underground-system/) | Medium | [1396-design-underground-system.cpp](problems/1396-design-underground-system.cpp) | open trips map + route aggregates |

## Practice ladder

Design problems live mostly on LeetCode (judges like CSES/Codeforces read a single input, so they rarely
ask for a class):

1. [LeetCode 232 - Implement Queue using Stacks](https://leetcode.com/problems/implement-queue-using-stacks/) - amortized O(1) with two stacks
2. [LeetCode 705 - Design HashSet](https://leetcode.com/problems/design-hashset/) - chaining or open addressing
3. [LeetCode 155 - Min Stack](https://leetcode.com/problems/min-stack/) - store the running minimum with each element
4. [LeetCode 981 - Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) - versions + binary search
5. [LeetCode 355 - Design Twitter](https://leetcode.com/problems/design-twitter/) - merge k recent lists with a heap
6. [LeetCode 2034 - Stock Price Fluctuation](https://leetcode.com/problems/stock-price-fluctuation/) - map + multiset / lazy-deletion heaps
7. [LeetCode 295 - Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) - two heaps
8. [LeetCode 432 - All O`one Data Structure](https://leetcode.com/problems/all-oone-data-structure/) - bucket list like LFU

## Interview Q&A

**Q: Why a doubly linked list in LRU and not a singly linked one or a vector?**
A: Removing a node from the middle in O(1) needs its predecessor - a doubly linked list has it. A vector
needs O(n) shifting, and a singly linked list needs O(n) to find the predecessor.

**Q: How would you make the LRU cache thread-safe?**
A: Simplest: one mutex around every method (note `get` also mutates the order, so a reader-writer lock
does not help much). For higher throughput, shard the key space into N independent LRUs each with its
own lock, or use approximate LRU (CLOCK / sampled eviction, as Redis does) to avoid reordering on every read.

**Q: LRU vs LFU - when is each better?**
A: LRU adapts quickly to changing access patterns but a one-time scan can flush hot items. LFU keeps
long-term popular items but adapts slowly and old popularity sticks around - usually fixed with aging/decay
(or hybrids like LFU with windows, W-TinyLFU).

**Q: How does your hash map handle growth?**
A: Track the load factor n / B; when it passes a threshold (~0.75-1), allocate 2B buckets and rehash
every entry - O(n) once, amortized O(1) per insert. Open addressing (linear probing) is more
cache-friendly but needs tombstones for deletes and a lower load factor.

**Q: In RandomizedSet, what if duplicates are allowed (LeetCode 381)?**
A: Map each value to a set of indices; on delete take any index of that value, move the last element
into it and fix the last element's index set.

**Q: How would you test a class whose output is random?**
A: Inject the random generator (seeded in tests), assert invariants (result is a member) rather than
values, and run a statistical check (chi-squared over many draws) separately.

**Q: How do you choose between O(1)-per-operation with big constants and O(log n) with a sorted map?**
A: Ask which operations are hot and whether ordering is needed. Ordered iteration, floor/ceiling or
range queries require a BST/skip list; pure key lookup prefers hashing. Also mention worst-case
guarantees (hash attacks) and memory overhead (list nodes cost ~3 pointers each).

**Q: SnapshotArray uses a lot of memory if every snap is followed by setting every index - what then?**
A: That is inherent if every value changes. Mention compaction (drop versions nobody can query),
copy-on-write chunks (persistent arrays), or a persistent segment tree for O(log n) per change.

## Follow-ups Google likes

* **Concurrency**: locks per shard, lock-free reads with versioning, what operations must be atomic.
* **Distribution**: LRU cache across machines (consistent hashing of keys to nodes, replication).
* **TTL / expiry**: add a min-heap or timing wheel keyed by expiry time; lazy expiry on access.
* **Persistence / crash safety**: append-only log + periodic snapshot (exactly the SnapshotArray idea).
* **Memory-bounded by bytes, not count**: track total size and evict until under the limit.
* **Iterators**: generic (templated) peeking iterator; iterator invalidation when the data changes.
* **Rate limiting** (relative of 933): sliding window log vs fixed window counters vs token bucket.
