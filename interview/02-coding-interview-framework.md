# 02 — Coding interview framework (the 45-minute script)

Use the same script for every practice problem until it is automatic. The interviewer can only score what they
see and hear, so the script is designed to make your thinking visible.

## The timeline

| Minutes | Phase | You say / do | Output |
|---|---|---|---|
| 0–3 | Intro | 30-second intro of yourself; listen to the problem | — |
| 3–8 | **Clarify** | Restate the problem, ask about inputs, constraints, edge cases | Written assumptions |
| 8–10 | **Examples** | Work one normal example and one edge case by hand | 2 examples in the doc |
| 10–13 | **Brute force** | State the obvious solution and its complexity | One sentence + Big-O |
| 13–20 | **Optimize** | Find the bottleneck, apply a pattern, agree on the approach | Approach + complexity, agreed |
| 20–35 | **Code** | Write clean code, narrate the non-obvious parts | Complete code |
| 35–40 | **Test** | Dry-run your example, then edge cases; fix bugs calmly | Verified code |
| 40–45 | **Follow-ups / questions** | Discuss extensions, then ask your questions | — |

If the problem is easy, you will get a follow-up — finishing early is good, not suspicious.

## Step 1 — Clarify (3–5 min)

Restate in your own words: *"So I get an array of up to 10^5 integers and must return the length of the longest
subarray whose sum is at most k — is that right?"*

Questions to pick from:

| Area | Questions |
|---|---|
| Input | Type and range of values? Negative numbers? Duplicates? Sorted? Empty input possible? |
| Size | How large is n? (n ≤ 20 → exponential OK; n ≤ 10^3 → O(n²); n ≤ 10^5–10^6 → O(n log n) or O(n)) |
| Output | Return value or modify in place? Any valid answer or a specific one (smallest, first)? What if no answer? |
| Strings | ASCII / lowercase only / Unicode? Case-sensitive? |
| Graphs/trees | Directed? Weighted? Can it have cycles? Connected? Is the tree balanced / a BST? |
| Environment | Fits in memory? Called once or many times (precompute)? Streaming? |

Write the agreed assumptions as a comment block at the top of the doc.

## Step 2 — Examples (2 min)

* Use the interviewer's example, then make **your own small one** (4–6 elements) that exercises the tricky part.
* Write an edge case: empty, single element, all equal, all negative, already sorted, no valid answer.
* Compute the expected output by hand — this is often where the insight appears.

## Step 3 — Brute force (2–3 min)

*"The straightforward way is to try every pair (i, j) and sum the subarray: O(n³), or O(n²) with prefix sums.
With n = 10^5 that is too slow, so let me look for something better."*

Why: it proves you understand the problem, gives a fallback, and the bottleneck it exposes points to the
optimization. **Do not code it** unless the interviewer asks or you are stuck.

## Step 4 — Optimize (5–8 min)

Ask yourself, out loud:

1. **What work is repeated?** → precompute (prefix sums, hash map of seen values, memoization).
2. **Is there an order I can exploit?** → sort, two pointers, binary search, monotonic stack.
3. **Can I keep a window / running state?** → sliding window, running max/min.
4. **Do I need the k best / the current best repeatedly?** → heap.
5. **Is it about connections/dependencies?** → graph: BFS (unweighted), Dijkstra, topological sort, DSU.
6. **Choices with overlapping subproblems?** → DP: define state, transition, base case, order.
7. **Can I guess the answer and verify it?** → binary search on the answer.
8. **Is the constraint tiny (n ≤ 20)?** → bitmask / backtracking.

Pattern hints from constraints and wording:

| Signal | Likely tool |
|---|---|
| "subarray/substring" + condition | Sliding window, prefix sums + hash map |
| "sorted array", "minimum possible maximum" | Binary search (on index or on answer) |
| "next greater/smaller" | Monotonic stack |
| "k largest/smallest", "merge k" | Heap |
| "shortest path", "minimum steps" in grid | BFS / Dijkstra / 0-1 BFS |
| "all combinations/permutations" | Backtracking |
| "number of ways", "min cost" with choices | DP |
| "prefix" queries over words | Trie |
| "connected groups", dynamic connectivity | DSU |

**Before coding, get agreement:** *"My plan is a sliding window with a hash map of counts; O(n) time and O(k) space.
Does that sound good, or should I consider something else?"*

## Step 5 — Code (12–15 min)

* Write the **function signature first**, then the main loop, then helpers.
* Use **meaningful names** (`left`, `right`, `windowSum`, not `i`, `j`, `s` for everything).
* Extract helpers for anything non-trivial (`inBounds`, `buildGraph`).
* Narrate the *why*, not every keystroke: *"I shrink the window while the sum exceeds k, so the invariant is
  that the window is always valid when I update the answer."*
* If you are unsure about a detail (off-by-one), leave a `// check` note and continue; revisit during testing.
* Don't optimize prematurely; finish a correct version first.
* Handle edge cases explicitly at the top (`if (nums.empty()) return 0;`) when it simplifies the logic.

## Step 6 — Test (4–5 min)

1. **Dry-run** your small example line by line, tracking variables in a comment table.
2. Run **edge cases**: empty, one element, duplicates, negative numbers, max values (overflow → `long long`).
3. Re-read the code for: off-by-one, uninitialized variables, integer overflow, wrong comparator direction,
   forgetting to mark visited, returning inside a loop too early.
4. **State the complexity** again, now from the code.
5. When you find a bug, say *"I see a bug here: …"* and fix it. Finding your own bug is a positive signal.

## Step 7 — Follow-ups

Be ready for: *"What if the input does not fit in memory?"* (stream / external sort / chunk + merge),
*"What if this is called millions of times?"* (precompute, cache), *"Can you do it in O(1) extra space?"*,
*"How would you parallelize it?"*, *"What if values can be negative?"*, *"How would you test this in production?"*

## Thinking out loud — useful phrases

| Situation | Phrase |
|---|---|
| Starting | "Let me make sure I understand the problem…" |
| Assumptions | "I'll assume the input fits in memory; let me know if not." |
| Brute force | "A naive approach would be …, which is O(n²). Let's see where the repeated work is." |
| Trade-off | "I could use a hash map for O(1) lookups at the cost of O(n) memory, or sort for O(1) extra space." |
| Choosing | "I'll go with the heap because we only need the top k at any time." |
| Checking in | "Does this approach sound reasonable before I start coding?" |
| Coding | "This loop maintains the invariant that…" |
| Unsure | "I'm not 100% sure about this boundary — I'll mark it and verify with the example." |
| Testing | "Let me trace through [2, 7, 11] with target 9…" |
| Finishing | "Time is O(n log n) for the sort; space is O(n) for the map." |

## When you are stuck

1. **Say that you are thinking**, then think in structured steps — silence for > 1 minute is the worst signal.
2. Go back to **small examples**; solve one by hand and notice what you did.
3. **Simplify the problem**: sorted input? only positive numbers? k = 1? a tree instead of a graph?
4. Walk through the **pattern list** above aloud.
5. Ask for a nudge politely: *"I'm considering X and Y; is one of them closer to what you had in mind?"*
6. **Take hints gracefully** and build on them; using a hint well is still a positive signal.
7. If time is running out, **code the brute force cleanly** and explain how you would optimize.

## Common mistakes

- [ ] Coding before clarifying — solving the wrong problem.
- [ ] Jumping to an optimal solution without explaining how you got there.
- [ ] Long silences; or the opposite, talking without writing anything.
- [ ] Ignoring the interviewer's hints or arguing with them.
- [ ] Messy code: single-letter names, 60-line functions, copy-pasted blocks.
- [ ] Not testing, or "testing" by re-reading the code instead of tracing values.
- [ ] Wrong complexity (forgetting sorting, string copies, recursion stack, hash map worst case).
- [ ] Overflow with `int`; off-by-one in binary search; mutating input without asking.
- [ ] Giving up on a follow-up instead of reasoning about it.

## What interviewers write down (self-scoring rubric)

Score yourself 1–4 on each row after every practice problem (4 = strong hire signal).

| Dimension | 1 (weak) | 2 | 3 | 4 (strong) |
|---|---|---|---|---|
| Clarification | Started coding immediately | Asked one obvious question | Covered inputs, size, edge cases | Also surfaced ambiguity the interviewer hadn't mentioned |
| Approach | No working approach | Brute force only | Optimal with significant hints | Optimal mostly independently, compared alternatives |
| Code quality | Doesn't compile in principle / unreadable | Works but messy | Clean, minor issues | Clean, idiomatic, well-structured, good names |
| Correctness | Major bugs | Bugs found by interviewer | Minor bugs, self-found | Correct, edge cases handled |
| Complexity | Wrong or not stated | Stated with errors | Correct time | Correct time + space, explained trade-offs |
| Testing | None | Re-read only | Dry run on an example | Dry run + edge cases, found own bugs |
| Communication | Silent or confusing | Explained when asked | Narrated key decisions | Collaborative, clear, adapted to feedback |
| Speed | Did not finish | Finished main problem late | Finished on time | Finished + handled follow-up |

Typical interviewer notes look like: *"Asked about duplicates and negative values. Proposed O(n²) brute force,
then O(n) with hash map after brief thought. Clean C++, one off-by-one found during own dry run. Correctly stated
O(n)/O(n). Handled follow-up for streaming input."* — aim to make your interviewer able to write that.
