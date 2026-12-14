# DSA for coding interviews — 22 patterns, 200+ tested solutions

> 🟧 Every `problems/NNNN-*.cpp` here is **LeetCode problem NNNN**. Codeforces/AtCoder/beecrowd solutions are in
> [`competitive-programming/`](../competitive-programming/). Full list by platform: [PROBLEMS-INDEX.md](../PROBLEMS-INDEX.md).

Every topic folder has:

* **README.md**: beginner intuition with a real-life analogy and a dry run, signals that point to the pattern,
  a C++ template, complexity, pitfalls, a problem table, Interview Q&A, follow-ups Google likes, and a practice ladder
  (LeetCode + Codeforces + CSES + AtCoder).
* **problems/*.cpp**: one file per problem, with the task in my own words, why the idea works, complexity, pitfalls,
  the solution, and asserted tests. CI compiles and runs every file on each push.

Run any solution: `g++ -std=c++17 -O2 dsa/02-arrays-and-hashing/problems/0001-two-sum.cpp -o a && ./a`

| # | Topic | Problems | Study week (see [roadmap](../roadmap/)) |
|---|---|---|---|
| 01 | [Complexity & C++ STL](01-complexity-and-cpp-stl/) | STL cheat sheet | 1–2 |
| 02 | [Arrays & Hashing](02-arrays-and-hashing/) | 10 | 3 |
| 03 | [Two Pointers](03-two-pointers/) | 8 | 3 |
| 04 | [Sliding Window](04-sliding-window/) | 8 | 4 |
| 05 | [Stack & Monotonic Stack](05-stack-and-monotonic-stack/) | 8 | 4 |
| 06 | [Binary Search](06-binary-search/) | 9 | 5 |
| 07 | [Linked List](07-linked-list/) | 10 | 5 |
| 08 | [Trees](08-trees/) | 16 | 6 |
| 09 | [Tries](09-tries/) | 5 | 6 |
| 10 | [Heaps & Priority Queue](10-heaps-and-priority-queue/) | 9 | 7 |
| 11 | [Backtracking](11-backtracking/) | 11 | 7 |
| 12 | [Graphs](12-graphs/) | 13 | 8 |
| 13 | [Advanced Graphs](13-advanced-graphs/) | 9 | 9 |
| 14 | [Dynamic Programming 1D](14-dynamic-programming-1d/) | 12 | 10 |
| 15 | [Dynamic Programming 2D](15-dynamic-programming-2d/) | 13 | 11 |
| 16 | [Greedy](16-greedy/) | 9 | 10 |
| 17 | [Intervals](17-intervals/) | 8 | 9 |
| 18 | [Bit Manipulation](18-bit-manipulation/) | 9 | 11 |
| 19 | [Math & Number Theory](19-math-and-number-theory/) | 10 + toolkit | 12 |
| 20 | [Strings](20-strings/) | 8 + algorithms file | 12 |
| 21 | [Range Queries](21-range-queries/) | 7 + structures file | 12 |
| 22 | [Design](22-design/) | 10 | 12 |

## How to study one topic

1. Read the README up to the template. Type the template out yourself.
2. For each problem: read only the **Task** line, close the file, and solve it with a 25-minute timer.
3. Stuck? Read the **Idea** line only, then try again. Still stuck after 10 more minutes? Read the solution, then close it and rewrite it from memory.
4. Answer the README's **Interview Q&A** out loud, as if an interviewer asked you.
5. Log misses in [`roadmap/progress-tracker.md`](../roadmap/progress-tracker.md) and re-solve on day +3 and day +7.
6. Do the **Practice ladder** problems for extra reps.
