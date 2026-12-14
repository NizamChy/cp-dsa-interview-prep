# 17 · Intervals

Interval problems work with ranges `[start, end]`: meetings, bookings, balloons, time windows. Almost every
solution starts by **sorting** (by start or by end) so that overlaps can be handled in one left-to-right pass,
sometimes with a heap or an ordered map to track what is still "open".

## Beginner intuition

**Analogy: your calendar.** Meetings are blocks of time. Questions you naturally ask: "do any of these clash?",
"if I combine back-to-back blocks, what busy periods do I get?", "how many rooms do I need so nobody clashes?".
Looking at a messy, unordered list of meetings is hard; laying them out on a timeline from earliest to
latest makes each question a single sweep with your finger.

**Dry run 1: Merge Intervals (LC 56) on `[[1,3], [2,6], [8,10], [15,18]]`** (already sorted by start).

```
time:   1  2  3  4  5  6  7  8  9  10 ...  15 16 17 18
[1,3]   |-----|
[2,6]      |-----------|
[8,10]                       |-----|
[15,18]                                    |--------|
merged  |--------------|     |-----|       |--------|
        [1,6]                [8,10]        [15,18]
```

| step | interval | last merged | overlap? (`start <= last.end`) | result so far |
|---|---|---|---|---|
| 1 | [1,3] | - | - (first) | [1,3] |
| 2 | [2,6] | [1,3] | 2 <= 3 yes -> end = max(3,6) | [1,6] |
| 3 | [8,10] | [1,6] | 8 <= 6 no -> new block | [1,6] [8,10] |
| 4 | [15,18] | [8,10] | 15 <= 10 no -> new block | [1,6] [8,10] [15,18] |

**Dry run 2: how many rooms? (sweep line)** Meetings `[0,30], [5,10], [15,20]`. Turn each meeting into two
events, `+1` at the start and `-1` at the end, sort them, and keep a running sum.

| time | event | rooms in use |
|---|---|---|
| 0 | +1 (start [0,30]) | 1 |
| 5 | +1 (start [5,10]) | **2** |
| 10 | -1 (end [5,10]) | 1 |
| 15 | +1 (start [15,20]) | **2** |
| 20 | -1 (end [15,20]) | 1 |
| 30 | -1 (end [0,30]) | 0 |

The peak of the running sum, **2**, is the number of rooms needed.

## Sort by start vs sort by end

| Sort by **start** | Sort by **end** |
|---|---|
| Merging / unions: LC 56, 57, 1288 (tie-break end desc) | Choosing the max set of non-overlapping intervals: LC 435 |
| Sweeping with "currently open" intervals in a heap: rooms, LC 1851 | Minimum points to stab every interval: LC 452 |
| Natural timeline order | Greedy "finish earliest leaves the most room" (exchange argument) |

Rule of thumb: **combining** intervals -> start. **Selecting/stabbing** intervals -> end.

## Signals

- Input is a list of pairs `[start, end]`, or times, bookings, ranges, segments.
- "Overlap", "merge", "conflict", "free time", "cover", "minimum rooms/arrows/removals".
- Point queries against many intervals ("which interval contains x?") -> sort both and sweep offline.
- Online bookings / dynamic insert -> ordered map (`std::map`) keyed by start.

## Templates

```cpp
// Merge (sort by start)
sort(v.begin(), v.end());
vector<vector<int>> out;
for (auto& iv : v)
    if (!out.empty() && iv[0] <= out.back()[1]) out.back()[1] = max(out.back()[1], iv[1]);
    else out.push_back(iv);

// Overlap test for closed intervals [a,b] and [c,d]
bool overlap = max(a, c) <= min(b, d);      // use < for half-open [a,b) [c,d)

// Max non-overlapping set / min arrows (sort by end)
sort(v.begin(), v.end(), [](auto& x, auto& y) { return x[1] < y[1]; });
long long lastEnd = LLONG_MIN; int chosen = 0;
for (auto& iv : v) if (iv[0] > lastEnd /* >= if touching is allowed */) { ++chosen; lastEnd = iv[1]; }

// Sweep line with events: max simultaneous intervals
vector<pair<int,int>> ev;
for (auto& iv : v) { ev.push_back({iv[0], +1}); ev.push_back({iv[1], -1}); }
sort(ev.begin(), ev.end());   // at equal times, -1 sorts before +1 -> half-open [s, e) semantics
int cur = 0, best = 0;
for (auto& [t, d] : ev) best = max(best, cur += d);

// Meeting rooms with a min-heap of end times (sort by start)
sort(v.begin(), v.end());
priority_queue<int, vector<int>, greater<int>> ends;
for (auto& iv : v) {
    if (!ends.empty() && ends.top() <= iv[0]) ends.pop();   // reuse the room that frees up earliest
    ends.push(iv[1]);
}
int rooms = ends.size();

// Online non-overlapping bookings with an ordered map (start -> end), half-open
auto it = m.lower_bound(s);
bool ok = (it == m.end() || it->first >= e) && (it == m.begin() || prev(it)->second <= s);
```

### Meeting rooms with a min-heap (LeetCode 253, premium)

LC 253 "Meeting Rooms II" asks for the minimum number of rooms. Sort meetings by start. Keep a min-heap of the
end times of meetings currently holding a room. For each meeting: if the earliest-ending room is free by now
(`top <= start`), pop it (the new meeting takes that room); then push the new meeting's end. The heap size is
the number of rooms in use, and it never shrinks below the peak, so its final size is the answer.
Why the earliest-ending room? It is the room most likely to be free; if even it is busy, every room is busy
and a new one is unavoidable. Complexity O(n log n). The sweep-line version above gives the same number.

## Complexity

Sorting dominates: `O(n log n)` time. Scans are `O(n)`; heaps/ordered maps add `O(log n)` per operation.
Two already-sorted lists (LC 986) need only `O(n + m)`.

## Common pitfalls

- Closed `[a,b]` vs half-open `[a,b)`: decides whether touching intervals overlap (LC 56 merges `[1,4],[4,5]`;
  LC 435 lets them coexist; LC 729 is half-open).
- Merging with `out.back()[1] = iv[1]` instead of `max(...)`: a nested interval shrinks the block.
- Sorting by the wrong key, or forgetting the tie-break (LC 1288 needs end descending on equal starts).
- Comparator overflow with values near `INT_MIN/INT_MAX` (LC 452): compare, never subtract.
- Sweep-line ties: decide whether an end at time t frees the room for a start at time t.
- Offline queries: sort query **indices**, not values, so answers go back to the right positions.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 57 | [Insert Interval](https://leetcode.com/problems/insert-interval/) | Medium | [0057](problems/0057-insert-interval.cpp) | Copy before, absorb overlapping, copy after: O(n) |
| 56 | [Merge Intervals](https://leetcode.com/problems/merge-intervals/) | Medium | [0056](problems/0056-merge-intervals.cpp) | Sort by start; extend or open a new block |
| 435 | [Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) | Medium | [0435](problems/0435-non-overlapping-intervals.cpp) | Sort by end, keep the earliest finisher |
| 1851 | [Minimum Interval to Include Each Query](https://leetcode.com/problems/minimum-interval-to-include-each-query/) | Hard | [1851](problems/1851-minimum-interval-to-include-each-query.cpp) | Offline sorted queries + min-heap by length, lazy deletion |
| 986 | [Interval List Intersections](https://leetcode.com/problems/interval-list-intersections/) | Medium | [0986](problems/0986-interval-list-intersections.cpp) | Two pointers; advance the one that ends first |
| 452 | [Minimum Number of Arrows to Burst Balloons](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/) | Medium | [0452](problems/0452-minimum-number-of-arrows-to-burst-balloons.cpp) | Sort by end, shoot at the end |
| 1288 | [Remove Covered Intervals](https://leetcode.com/problems/remove-covered-intervals/) | Medium | [1288](problems/1288-remove-covered-intervals.cpp) | Start asc, end desc; covered iff end <= max end so far |
| 729 | [My Calendar I](https://leetcode.com/problems/my-calendar-i/) | Medium | [0729](problems/0729-my-calendar-i.cpp) | Ordered map; check only the two neighbours |

## Practice ladder (easy to hard)

1. [LeetCode 228 - Summary Ranges](https://leetcode.com/problems/summary-ranges/)
2. [CSES 1619 - Restaurant Customers](https://cses.fi/problemset/task/1619) (sweep line, max overlap)
3. [LeetCode 1094 - Car Pooling](https://leetcode.com/problems/car-pooling/) (events / difference array)
4. [CSES 1629 - Movie Festival](https://cses.fi/problemset/task/1629) (sort by end)
5. [LeetCode 731 - My Calendar II](https://leetcode.com/problems/my-calendar-ii/)
6. [CSES 1164 - Room Allocation](https://cses.fi/problemset/task/1164) (meeting rooms + output assignment)
7. [LeetCode 732 - My Calendar III](https://leetcode.com/problems/my-calendar-iii/) (sweep with a map, or a segment tree)
8. [CSES 1632 - Movie Festival II](https://cses.fi/problemset/task/1632) (k members, multiset greedy)
9. [LeetCode 1235 - Maximum Profit in Job Scheduling](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) (sort by end + DP + binary search)
10. [LeetCode 715 - Range Module](https://leetcode.com/problems/range-module/) (ordered map of disjoint intervals)

## Interview Q&A

**Q: When do you sort by start and when by end?**
A: Start when combining intervals or sweeping a timeline (merge, insert, rooms). End when selecting as many
disjoint intervals as possible or stabbing them with few points: the earliest finisher leaves the most room
(exchange argument).

**Q: Meeting Rooms II: heap or sweep line?**
A: Both are O(n log n). The sweep line (+1/-1 events, running max) is shortest and generalises to "max
overlap" questions. The heap version also tells you which room frees up and can be extended to assign rooms.

**Q: How do you handle intervals that touch, like [1,2] and [2,3]?**
A: Clarify the semantics first. Closed intervals overlap at the shared point; half-open bookings don't. In
code it is a `<` vs `<=` decision; in a sweep it's the tie order of `-1` vs `+1` events.

**Q: Insert Interval: why not just append and re-run merge?**
A: It works but costs O(n log n). The input is already sorted, so a single pass splits it into before /
overlapping / after in O(n).

**Q: My Calendar: why only check two neighbours?**
A: Stored bookings are disjoint and sorted by start, so they're sorted by end too. Anything overlapping
`[s, e)` must be either the first booking starting at or after `s` or the last one starting before `s`;
anything farther away is blocked by those two.

**Q: Many point queries "which intervals contain x?" online?**
A: Interval tree or segment tree over compressed coordinates for online queries; offline, sort queries and
sweep with a heap (LC 1851). For "how many intervals contain x", two sorted arrays of starts and ends plus
binary search give `#starts <= x - #ends < x`.

**Q: How would Merge Intervals work on data that doesn't fit in memory?**
A: External sort by start (sorted runs + k-way merge), then the same streaming merge, which needs only the
current block in memory. Distributed: range-partition by start, merge each partition, then fix blocks that
cross partition boundaries.

**Q: Why does LC 1851 pop only from the top of the heap?**
A: Lazy deletion. An expired interval deeper in the heap is harmless until it reaches the top; then it gets
popped. Each interval is pushed and popped once, so the total is O(n log n).

## Follow-ups Google likes

- Meeting Rooms II returning which room each meeting gets (CSES Room Allocation).
- Employee free time: merge everyone's busy intervals, report the gaps (LC 759, premium).
- My Calendar II/III: allow double booking but not triple; report max concurrent bookings.
- Streaming intervals: a data structure supporting add-interval and query-merged-list (LC 352, LC 715).
- Weighted interval scheduling: maximise total value instead of count (sort by end + DP, LC 1235).
- Intervals on a circle (times past midnight): split wrapping intervals in two.
