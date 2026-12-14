# CP · DSA · Interview Prep

[![CI](https://github.com/NizamChy/cp-dsa-interview-prep/actions/workflows/ci.yml/badge.svg)](https://github.com/NizamChy/cp-dsa-interview-prep/actions/workflows/ci.yml)

One repo to go from **"I just learned loops"** to **ready for a Google software-engineer interview**: a beginner
on-ramp, 22 DSA interview patterns with 200+ tested C++ solutions, a competitive-programming library, my own contest
and sheet solutions, and guides for the hiring process, behavioral, system design and CS fundamentals.

Every `.cpp` here is compiled by CI on each push, and every interview solution also runs its own tests.

## Where is what? (LeetCode vs Codeforces vs others)

| Platform | Folder | Full list |
|---|---|---|
| 🟧 **LeetCode**: 202 interview problems | [`dsa/<topic>/problems/`](dsa/); the file `NNNN-title.cpp` is LeetCode #NNNN | [PROBLEMS-INDEX → LeetCode](PROBLEMS-INDEX.md#leetcode) |
| 🟦 **Codeforces** | [`competitive-programming/codeforces/`](competitive-programming/codeforces/) (+ some in `bootcamp-contests/`) | [→ Codeforces](PROBLEMS-INDEX.md#codeforces) |
| 🟦 **Assiut newcomers sheets** (Codeforces group) | [`competitive-programming/assiut-newcomers-sheet/`](competitive-programming/assiut-newcomers-sheet/) | [→ Assiut](PROBLEMS-INDEX.md#assiut-newcomers-sheets-codeforces-group) |
| ⬛ **AtCoder** · 🟩 **beecrowd** · ⬜ HackerRank/UVa | [`competitive-programming/`](competitive-programming/) | [→ AtCoder](PROBLEMS-INDEX.md#atcoder) |
| 📚 **CSES** + extra practice (links only) | "Practice ladder" in each `dsa/<topic>/README.md`, [first 100 problems](00-start-here/05-first-100-problems.md) | – |

👉 **[PROBLEMS-INDEX.md](PROBLEMS-INDEX.md)** lists every solved problem, grouped by platform, with the problem link and solution file.

## Start here

| If you are… | Go to |
|---|---|
| A complete beginner | [`00-start-here/`](00-start-here/): setup, C++ basics, how judges work, first 100 problems, FAQ |
| Ready to follow a plan | [`roadmap/`](roadmap/): 16-week plan + [progress tracker](roadmap/progress-tracker.md) |
| Preparing for coding rounds | [`dsa/`](dsa/): 22 patterns, notes + Q&A + solutions |
| Doing contests | [`cp-templates/`](cp-templates/) + [`competitive-programming/`](competitive-programming/) |
| Close to interviews | [`interview/`](interview/): process, framework, Googleyness, system design, CS Q&A, resume, mocks |
| Looking for books, sites, channels | [`resources/`](resources/) |

## What's inside

```
00-start-here/            beginner guides + self-tested C++ basics (code/)
roadmap/                  16-week plan, progress tracker
dsa/                      22 interview patterns
  NN-topic/README.md        intuition, template, pitfalls, Q&A, practice ladder
  NN-topic/problems/*.cpp   solution + explanation + asserted tests
cp-templates/             contest library: DSU, segment tree, Dijkstra, LCA, modint, Dinic, ...
competitive-programming/  my 190 solutions: Codeforces, AtCoder, beecrowd, Assiut sheets, bootcamp contests
interview/                Google hiring process, 45-min coding framework, behavioral, system design, CS Q&A
resources/                curated free resources
PROBLEMS-INDEX.md         every solved problem grouped by platform (generated)
scripts/check.sh          compiles everything (used by CI)
scripts/gen-index.js      regenerates PROBLEMS-INDEX.md
```

## The 22 DSA patterns

| | | | |
|---|---|---|---|
| [01 Complexity & STL](dsa/01-complexity-and-cpp-stl/) | [02 Arrays & Hashing](dsa/02-arrays-and-hashing/) | [03 Two Pointers](dsa/03-two-pointers/) | [04 Sliding Window](dsa/04-sliding-window/) |
| [05 Stack](dsa/05-stack-and-monotonic-stack/) | [06 Binary Search](dsa/06-binary-search/) | [07 Linked List](dsa/07-linked-list/) | [08 Trees](dsa/08-trees/) |
| [09 Tries](dsa/09-tries/) | [10 Heaps](dsa/10-heaps-and-priority-queue/) | [11 Backtracking](dsa/11-backtracking/) | [12 Graphs](dsa/12-graphs/) |
| [13 Advanced Graphs](dsa/13-advanced-graphs/) | [14 DP 1D](dsa/14-dynamic-programming-1d/) | [15 DP 2D](dsa/15-dynamic-programming-2d/) | [16 Greedy](dsa/16-greedy/) |
| [17 Intervals](dsa/17-intervals/) | [18 Bit Manipulation](dsa/18-bit-manipulation/) | [19 Math & Number Theory](dsa/19-math-and-number-theory/) | [20 Strings](dsa/20-strings/) |
| [21 Range Queries](dsa/21-range-queries/) | [22 Design](dsa/22-design/) | | |

## Build and test

```bash
# one file
g++ -std=c++17 -O2 dsa/02-arrays-and-hashing/problems/0001-two-sum.cpp -o a && ./a

# everything (needs g++ with C++17, e.g. Linux, WSL, MSYS2 or WinLibs on Windows)
bash scripts/check.sh
```

File naming and format rules are in [CONTRIBUTING.md](CONTRIBUTING.md).

## Honest note

No repo guarantees an offer. What works is steady practice: solve, review your misses, do mock interviews, repeat.
This repo gives you the map, the notes and checked solutions. The reps are on you. Good luck! 🚀
