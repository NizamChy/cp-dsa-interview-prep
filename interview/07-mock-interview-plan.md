# 07 — Mock interview plan

Solving problems alone builds skill; mock interviews build **performance**: talking while thinking, handling
pressure, writing code without a compiler, and finishing in 45 minutes. Start mocks once you can solve most
medium problems in a topic (around week 3 of preparation) and do at least **one per week**, **two to three per week**
in the final month.

## Where to get mocks

| Option | Cost | Pros | Cons |
|---|---|---|---|
| Peers (friends, contest teammates, study group) | Free | Flexible, repeatable, you also practice interviewing | Feedback quality varies; use the rubric below |
| Pramp (peer-to-peer platform) | Free tier | Strangers = realistic nerves; you interview each other | Partner quality varies |
| interviewing.io | Free peer practice + paid sessions with experienced interviewers | Anonymous, realistic, high-quality feedback in paid sessions | Paid sessions are expensive |
| Paid mentors / ex-FAANG coaches | Paid | Targeted feedback | Cost; check reviews |
| Self-mock (record yourself) | Free | Any time, honest replay | No interruptions or hints |

## How to run a peer mock (45 + 15 minutes)

**Before:** the interviewer picks a problem the candidate hasn't seen (use the prompts below), reads the solution,
and prepares 1–2 follow-ups and 2 hints of increasing strength.

| Minutes | Interviewer | Candidate |
|---|---|---|
| 0–2 | Short intro, paste the problem in a plain doc (no IDE) | Read, restate |
| 2–40 | Answer clarifying questions; stay mostly silent; give a hint only after ~5 minutes of no progress | Follow the [framework](02-coding-interview-framework.md) |
| 40–45 | Ask a follow-up or "what would you test?" | Discuss; ask a question back |
| 45–60 | Fill the rubric, give 2 strengths + 2 improvements, specific examples | Take notes; no arguing |

Rules: video on, shared Google Doc or plain editor, no running code, timer visible, swap roles next session.

## Self-review rubric (score 1–4)

| Dimension | Questions to ask after the mock |
|---|---|
| Clarification | Did I restate the problem and ask about constraints, edge cases, input size? |
| Approach | Did I state a brute force? Did I reach the optimal approach? How many hints did I need? |
| Communication | Was I silent for more than a minute? Did I explain *why* before coding? |
| Code quality | Readable names, helpers, no duplicated blocks? Would it compile? |
| Correctness | Bugs left? Did I find my own bugs? |
| Testing | Did I dry-run with concrete values and edge cases? |
| Complexity | Stated time and space correctly without being asked? |
| Time | Finished coding by minute 35? |

Hire-bar guide: mostly 3s with no 1s ≈ likely pass; any 1 in correctness or approach ≈ needs work.

## Mock log template

Log each mock as a row in the **Mock log** table in [`roadmap/progress-tracker.md`](../roadmap/progress-tracker.md).

| Date | Platform / partner | Problem | Topic | Solved? | Hints | Time to code | Scores (Cl/Ap/Co/Q/Cr/T/Cx/Ti) | Top mistake | Action item |
|---|---|---|---|---|---|---|---|---|---|
| 2026-01-10 | Peer: A. | Merge intervals variant | Intervals | Yes | 0 | 28 min | 3/3/2/3/3/2/4/3 | Silent while coding | Narrate invariants |
| | | | | | | | | | |

Every 4 mocks: look at the "top mistake" column, pick the most frequent one and make it the focus of the next week.

## 20 Google-style practice prompts

These are written in the style of commonly reported Google interview questions (paraphrased, not actual leaked
questions). Each maps to a topic folder in [`../dsa/`](../dsa/) where the underlying pattern is covered.

| # | Prompt | Core pattern | Topic folder |
|---|---|---|---|
| 1 | Given a stream of integers, after each new value report whether any two values seen so far sum to a target. Discuss the read-heavy vs write-heavy versions. | Hash set, design trade-off | [02-arrays-and-hashing](../dsa/02-arrays-and-hashing/) |
| 2 | Given a sorted array rotated an unknown number of times, find a target in O(log n). Follow-up: duplicates allowed. | Modified binary search | [06-binary-search](../dsa/06-binary-search/) |
| 3 | Find the longest substring with at most k distinct characters. Follow-up: the input is a stream. | Sliding window + count map | [04-sliding-window](../dsa/04-sliding-window/) |
| 4 | Given daily temperatures, for each day return how many days until a warmer one. Follow-up: circular array. | Monotonic stack | [05-stack-and-monotonic-stack](../dsa/05-stack-and-monotonic-stack/) |
| 5 | Merge overlapping meeting intervals and compute the minimum number of rooms needed. | Sort + sweep / heap | [17-intervals](../dsa/17-intervals/) |
| 6 | Given a binary tree, return the values visible from the right side; follow-up: the left and bottom views. | BFS by level | [08-trees](../dsa/08-trees/) |
| 7 | Serialize and deserialize a binary tree to a string. | DFS / BFS encoding | [08-trees](../dsa/08-trees/) |
| 8 | Given a dictionary and a board of letters, find all words that can be formed by adjacent cells. | Trie + DFS backtracking | [09-tries](../dsa/09-tries/) |
| 9 | Return the k most frequent words in a log, ties broken alphabetically. Follow-up: the log doesn't fit in memory. | Heap + hashing | [10-heaps-and-priority-queue](../dsa/10-heaps-and-priority-queue/) |
| 10 | Generate all valid combinations of n pairs of parentheses; then count them without generating. | Backtracking (+ Catalan) | [11-backtracking](../dsa/11-backtracking/) |
| 11 | Count islands in a grid; follow-up: land is added one cell at a time — report the count after each addition. | BFS/DFS, then DSU | [12-graphs](../dsa/12-graphs/) |
| 12 | Given course prerequisites, return a valid order or report that it's impossible. | Topological sort | [12-graphs](../dsa/12-graphs/) |
| 13 | Given flights with prices, find the cheapest route from A to B with at most k stops. | Bellman-Ford / BFS by layers / Dijkstra with state | [13-advanced-graphs](../dsa/13-advanced-graphs/) |
| 14 | Given a list of words sorted in an alien language, derive the alphabet order. | Graph building + topological sort | [13-advanced-graphs](../dsa/13-advanced-graphs/) |
| 15 | Count the ways to decode a digit string where 1–26 map to letters. Follow-up: `*` wildcards. | 1D DP | [14-dynamic-programming-1d](../dsa/14-dynamic-programming-1d/) |
| 16 | Minimum edit distance between two strings; return the actual operations too. | 2D DP + reconstruction | [15-dynamic-programming-2d](../dsa/15-dynamic-programming-2d/) |
| 17 | Given gas stations on a circular route, find the starting station to complete the loop, or -1. | Greedy | [16-greedy](../dsa/16-greedy/) |
| 18 | Find the maximum XOR of any two numbers in an array. | Bitwise trie / prefix greedy | [18-bit-manipulation](../dsa/18-bit-manipulation/) |
| 19 | Support point updates and range-sum queries on an array with 10^5 operations. | Fenwick / segment tree | [21-range-queries](../dsa/21-range-queries/) |
| 20 | Design a data structure with `get`, `put` in O(1) that evicts the least recently used key; follow-up: LFU. | Hash map + doubly linked list | [22-design](../dsa/22-design/) |

More prompt ideas by folder when you need variety: complexity drills in
[01-complexity-and-cpp-stl](../dsa/01-complexity-and-cpp-stl/), pair-sum and container problems in
[03-two-pointers](../dsa/03-two-pointers/), list reversal/merge in [07-linked-list](../dsa/07-linked-list/),
gcd/primes/modular arithmetic in [19-math-and-number-theory](../dsa/19-math-and-number-theory/), and
pattern matching/palindromes in [20-strings](../dsa/20-strings/).

## A 6-week mock schedule

| Week | Mocks | Focus |
|---|---|---|
| 1 | 1 peer | Getting used to talking aloud; framework steps |
| 2 | 1 peer + 1 self-recorded | Clarification and brute-force-first habit |
| 3 | 2 (peer + Pramp) | Medium problems in 35 min; testing by dry run |
| 4 | 2 | Graphs + DP; follow-ups |
| 5 | 2–3 incl. one behavioral mock | Full loop simulation: 2 coding mocks back-to-back |
| 6 | 2 + 1 behavioral | Weakest topics from the log; then taper before the interview |

## Checklist

- [ ] Plain-doc environment set up (no autocomplete)
- [ ] Partner list of 3+ people; recurring weekly slot
- [ ] Mock log created and updated after every session
- [ ] All 20 prompts attempted under time; failed ones redone a week later
- [ ] At least one full "loop day" simulation (3 coding + 1 behavioral, with breaks)
