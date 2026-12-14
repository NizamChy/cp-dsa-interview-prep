# 01 · Complexity and the C++ STL

Before any pattern, two skills decide whether an interview solution is accepted: **estimating the
complexity you need from the constraints**, and **writing it fluently in C++ without fighting the
library**. This folder covers both. The runnable companion is
[`problems/stl-cheatsheet.cpp`](problems/stl-cheatsheet.cpp): every snippet below is asserted there.

## Beginner intuition

**Big-O is a question about growth, not about seconds.** Imagine finding a friend's name in a
printed phone book with 1 000 pages:

* Reading page by page from the start is **O(n)**: twice the pages, twice the work.
* Opening the middle, deciding "earlier or later", and halving again is **O(log n)**: twice the pages
  costs only *one* extra step. 1 000 pages take about 10 halvings; 1 000 000 pages only about 20.
* Comparing every page with every other page (looking for duplicate names) is **O(n²)**: twice the
  pages, four times the work.

We ignore constants because a slow O(n) program still beats a fast O(n²) program once n is large.

**Amortized cost, dry run.** A `vector` reserves extra room and doubles it when it is full. Watch
8 `push_back` calls (capacity starts at 1, a "copy" happens when the old items move to the bigger block):

| push # | size after | capacity after | items copied this push | total copies so far |
|---|---|---|---|---|
| 1 | 1 | 1 | 0 | 0 |
| 2 | 2 | 2 | 1 | 1 |
| 3 | 3 | 4 | 2 | 3 |
| 4 | 4 | 4 | 0 | 3 |
| 5 | 5 | 8 | 4 | 7 |
| 6 | 6 | 8 | 0 | 7 |
| 7 | 7 | 8 | 0 | 7 |
| 8 | 8 | 8 | 0 | 7 |

After 8 pushes only 7 copies happened in total: fewer than one copy per push on average. Some single
pushes are expensive (push 5 copied 4 items), but the **average over the whole sequence** stays
constant. That is what "amortized O(1)" means.

**The STL is your toolbox.** A `vector` is a row of numbered lockers, a `map` is a dictionary kept in
alphabetical order, an `unordered_map` is a coat check (hand over a name, get the item back
instantly, no order), a `priority_queue` is a hospital triage line (the most urgent case is always
next), a `stack` is a pile of plates, and a `queue` is a line at a shop.

## Big-O in one page

* **Big-O** is an upper bound on growth as the input grows: constants and lower-order terms are dropped.
  `3n² + 10n log n + 7` is `O(n²)`.
* **Big-Θ** is a tight bound; **Big-Ω** a lower bound. In interviews people say "O" and mean Θ: say the tight one.
* Analyse **worst case** unless asked otherwise, but name the average case when it differs
  (quicksort, hash tables, quickselect).
* Several inputs keep their own variables: BFS on a graph is `O(V + E)`, not `O(n)`. A grid is `O(R·C)`.
* Nested loops multiply, sequential blocks add. A loop that halves its range is `O(log n)`.

### Estimating from constraints

A judge (and an interviewer's mental model) runs about **10⁸ simple operations per second**.
Read the largest `n` and pick the complexity that fits:

| Largest n | Target complexity | Typical technique |
|---|---|---|
| n ≤ 10 | O(n!) | permutations, brute-force backtracking |
| n ≤ 20 | O(2ⁿ) or O(2ⁿ·n) | subsets, bitmask DP |
| n ≤ 500 | O(n³) | Floyd–Warshall, interval DP |
| n ≤ 5 000 | O(n²) | 2-D DP, all pairs |
| n ≤ 10⁶ | O(n log n) or O(n) | sorting, heaps, two pointers, hashing |
| n ≤ 10⁹ (or 10¹⁸) | O(log n) or O(1) | binary search, math, fast exponentiation |

If an interviewer gives no constraints, **ask** for them. If they say "as large as you like",
aim for linear or `n log n`.

### Amortized analysis

Some operations are expensive occasionally but cheap on average over any sequence.

* `vector::push_back` doubles capacity when full. Copying costs `1 + 2 + 4 + … + n < 2n` over `n`
  pushes, so each push is **amortized O(1)** (an individual push can be `O(n)`).
* **Monotonic stack / sliding window:** each element is pushed once and popped at most once, so the
  inner `while` loop does `O(n)` work **in total**, even though it sits inside a `for`.
* **Union-Find** with path compression and union by rank: `O(α(n))` amortized, effectively constant.
* Hash-table rehashing works like `vector` doubling: amortized O(1) insert.

Methods: aggregate (total cost / number of operations), accounting ("each element pays 2 coins"),
potential function. In interviews the aggregate argument ("each element enters and leaves once") is enough.

### Space complexity

* Count **extra** memory (auxiliary space). Whether the output counts is a convention: say which you use.
* Sorting in place: `std::sort` uses `O(log n)` stack. Merge sort needs `O(n)`.
* Memory sanity check: 10⁶ `int`s ≈ 4 MB, 10⁶ `long long`s ≈ 8 MB, a 5000×5000 `int` table ≈ 100 MB (too much
  for most judges; use rolling rows).

### Recursion-stack cost

* Every active call holds a stack frame, so recursion depth **is** space: DFS on a path-shaped tree of
  10⁵ nodes uses `O(n)` stack and can overflow the default 1–8 MB stack.
* Fibonacci-style recursion without memo is `O(2ⁿ)` time but only `O(n)` space (depth, not call count).
* Balanced divide and conquer (merge sort, a balanced BST) has `O(log n)` depth.
* Fix deep recursion by converting to an explicit stack or BFS, which Google interviewers like to hear.

## C++ STL cheat sheet

| Container | Underlying structure | Key operations | Cost |
|---|---|---|---|
| `vector<T>` | dynamic array | `push_back`, `[]`, `back`, `pop_back` | O(1) amortized / O(1) |
| `string` | dynamic char array | `+=`, `substr(pos, len)`, `find` | substr O(len), find O(n·m) worst |
| `deque<T>` | blocks of arrays | push/pop both ends, `[]` | O(1) |
| `stack<T>` / `queue<T>` | adapters over `deque` | `push`, `pop`, `top` / `front` | O(1) |
| `priority_queue<T>` | binary heap in a vector | `push`, `pop`, `top` | O(log n), O(log n), O(1) |
| `set<T>` / `map<K,V>` | red-black tree | `insert`, `erase`, `find`, `lower_bound` | O(log n) |
| `multiset<T>` | red-black tree | as `set`, keeps duplicates | O(log n) |
| `unordered_set` / `unordered_map` | hash table (chaining) | `insert`, `find`, `[]` | O(1) average, **O(n) worst** |

```cpp
// vector
vector<int> v(n, 0);                     // n zeros
vector<vector<int>> g(r, vector<int>(c, -1));
v.erase(remove_if(v.begin(), v.end(), pred), v.end());   // erase-remove idiom
(int)v.size() - 1                         // size() is unsigned: cast before subtracting

// string
s.substr(pos, len); s.find("ab") == string::npos; to_string(x); stoi(s); stoll(s);
stringstream ss(line); for (string w; ss >> w;) words.push_back(w);   // split on spaces

// pair / tuple: compare lexicographically, great as sort keys
auto [a, b] = p;  get<0>(t);

// map / unordered_map
m[key]++;                // inserts 0 first if missing
m.count(key); m.find(key) != m.end();   // these do NOT insert
m.lower_bound(k);        // ordered map only: first key >= k
um.reserve(n);           // avoid rehashing

// set / multiset
s.lower_bound(x);        // first >= x   (use the MEMBER function, std::lower_bound is O(n) on a set)
s.upper_bound(x);        // first > x
ms.erase(ms.find(x));    // remove ONE copy;  ms.erase(x) removes ALL copies

// priority_queue
priority_queue<int> maxHeap;                                         // default is MAX-heap
priority_queue<int, vector<int>, greater<int>> minHeap;
using pii = pair<int, int>;
priority_queue<pii, vector<pii>, greater<pii>> dijkstra;             // min by first, then second
auto cmp = [](const Task& a, const Task& b) { return a.pri < b.pri; };  // true = a goes BELOW b
priority_queue<Task, vector<Task>, decltype(cmp)> pq(cmp);           // highest pri on top

// deque, stack, queue
dq.push_front(x); dq.pop_back(); st.top(); q.front();   // check empty() before top/front/pop

// algorithms
sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second > b.second; });  // strict <, never <=
stable_sort(...);                                        // equal keys keep their order
lower_bound(v.begin(), v.end(), x) - v.begin();          // index of first >= x
upper_bound(v.begin(), v.end(), x) - v.begin();          // index of first >  x
accumulate(v.begin(), v.end(), 0LL);                     // 0LL, not 0, or the sum is an int
iota(idx.begin(), idx.end(), 0);                         // 0, 1, 2, ...
do { ... } while (next_permutation(v.begin(), v.end())); // sort first to get all n!
nth_element(v.begin(), v.begin() + k, v.end());          // k-th smallest at v[k], average O(n)
sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());  // dedupe
__builtin_popcount(x); __builtin_popcountll(x); __builtin_ctz(x); __builtin_clz(x);  // x != 0 for ctz/clz

// overflow
long long p = (long long)a * b;          // cast BEFORE multiplying
int mid = lo + (hi - lo) / 2;            // never (lo + hi) / 2 near INT_MAX
((a % m) + m) % m;                       // C++ % keeps the sign of a

// custom hash for pair keys (std::hash<pair> does not exist)
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        uint64_t key = ((uint64_t)(uint32_t)p.first << 32) | (uint32_t)p.second;
        return hash<uint64_t>()(key);   // see stl-cheatsheet.cpp for an anti-collision mixer
    }
};
unordered_map<pair<int, int>, int, PairHash> cell;
```

## Common pitfalls

* `int` overflow: sums of 10⁵ values up to 10⁹, products of two `int`s, `accumulate(..., 0)`.
* `v.size() - 1` when `v` is empty wraps to 18 quintillion.
* `map[key]` inside a read-only check silently inserts the key (and changes `size()`).
* Calling `erase` on an iterator, then incrementing it. Use `it = s.erase(it)`.
* Comparators with `<=` break `sort`'s strict-weak-ordering contract (undefined behaviour, can crash).
* `priority_queue` comparator meaning is inverted compared to `sort`.
* `unique` without `erase` leaves garbage at the end, and it only removes **adjacent** duplicates.
* Passing big containers by value to a recursive function: `O(n)` copy per call. Pass `const&`.
* `endl` flushes; use `'\n'` in loops.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| – | STL cheat sheet (self-test) | Easy | [stl-cheatsheet.cpp](problems/stl-cheatsheet.cpp) | Every container and algorithm above, each with an assert |

## Practice ladder

Easy to hard. These drill reading constraints and picking the right container.

1. [CSES 1068 – Weird Algorithm](https://cses.fi/problemset/task/1068) – loops and `long long` overflow.
2. [CSES 1083 – Missing Number](https://cses.fi/problemset/task/1083) – sum formula with `long long`.
3. [LeetCode 217 – Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) – `unordered_set`.
4. [CSES 1621 – Distinct Numbers](https://cses.fi/problemset/task/1621) – sort + `unique`, or a set.
5. [Codeforces 4C – Registration System](https://codeforces.com/problemset/problem/4/C) – `map<string,int>`.
6. [LeetCode 706 – Design HashMap](https://leetcode.com/problems/design-hashmap/) – build a hash table yourself.
7. [CSES 1091 – Concert Tickets](https://cses.fi/problemset/task/1091) – `multiset::upper_bound` and erase one copy.
8. [CSES 1619 – Restaurant Customers](https://cses.fi/problemset/task/1619) – sort events, sweep.

## Interview Q&A

1. **Why is `unordered_map` lookup O(1) on average but O(n) in the worst case?**
   It hashes the key to a bucket and scans that bucket's chain. With a good hash and load factor ≤ 1
   chains are short, but if many keys collide (bad hash, or adversarial input against `std::hash<int>`,
   which is the identity on GCC) every key lands in one bucket and each lookup scans `n` items.
   Fix: a randomized hash (splitmix64 with a time-based seed) or switch to `map` for guaranteed `O(log n)`.

2. **`map` or `unordered_map`?**
   `unordered_map` for pure lookups. `map` when you need ordering: smallest/largest key, `lower_bound`,
   range queries, or iterating in key order. `map` also has no worst-case blow-up and no rehash pauses.

3. **What does "amortized O(1)" mean for `push_back`, and is it the same as average case?**
   It is a guarantee over **any** sequence of operations: the total cost of `n` pushes is `O(n)`.
   Average case is an expectation over random inputs. Amortized needs no randomness.

4. **Your recursive DFS crashes on a 10⁵-node input. Why, and what do you do?**
   Stack overflow: depth equals the path length, and each frame takes stack memory. Rewrite with an
   explicit `stack`, or use BFS if order doesn't matter.

5. **How would you get the k largest of 10⁹ numbers arriving as a stream that doesn't fit in memory?**
   Keep a **min-heap of size k**: push each number, pop when the size exceeds k. `O(n log k)` time,
   `O(k)` memory. For a single k-th value on data that fits, `nth_element` is `O(n)` average.

6. **Time complexity of `sort`? Is it stable?**
   `std::sort` is introsort: `O(n log n)` worst case, not stable. `stable_sort` is merge-based,
   `O(n log n)` with extra memory (`O(n log² n)` if no memory is available), and stable.

7. **Why is `s = s + c` inside a loop slow but `s += c` fine?**
   `s + c` builds a new string each time (`O(len)` copy), giving `O(n²)` total. `+=` appends in
   place with amortized O(1). Same trap in Java/Python string concatenation.

8. **How do you hash a pair or a struct for `unordered_map`?**
   Provide a functor with `size_t operator()(const T&) const` and pass it as the third template
   argument, or encode the pair into one 64-bit integer. Don't combine with plain `h1 ^ h2`: `(a,b)` and
   `(b,a)` collide, and `(x,x)` always hashes to 0.

9. **What is the space complexity of quicksort?**
   `O(log n)` stack on average when you recurse on the smaller half first; `O(n)` worst case with naive
   recursion on both halves.

10. **When does the constant factor matter more than Big-O?**
    Small `n` (insertion sort beats merge sort below ~16 elements), cache behaviour (`vector` beats
    `list` and `set` for iteration), and hash tables versus a sorted vector with binary search for
    read-heavy small sets.

## Follow-ups Google likes

* "What if the input doesn't fit in memory?" → external sort, streaming with a heap, chunk + merge.
* "What if this runs on many machines?" → shard by hash, map-reduce, combine partial results.
* "Can you do it with O(1) extra space?" → in-place tricks, two pointers, reuse the input array.
* "What is the complexity in terms of both n and k?" → always keep separate variables.
* "Is your solution's worst case different from its average?" → hashing, quickselect, quicksort.
* "What if the values are 64-bit / can overflow?" → `long long`, `__int128`, or modular arithmetic.
