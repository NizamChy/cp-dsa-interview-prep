# Roadmap: zero to Google SWE offer

Two tracks run in parallel the whole time:

* **Interview track** (`dsa/`): pattern-by-pattern LeetCode-style problems. This is what the Google coding rounds test.
* **Contest track** (`competitive-programming/`, `cp-templates/`): Codeforces / AtCoder. It trains speed and
  correctness under pressure, and a good rating or ICPC result also strengthens a resume.

Budget: **~3 hours on weekdays, ~6 hours on weekends** (≈ 27 h/week). If you have less time, stretch each phase. Don't skip phases.

| Phase | Weeks | Goal | Exit criteria |
|---|---|---|---|
| 0. Foundations | 1–2 | C++ & STL fluency, Big-O | You can write any `dsa/01` STL snippet from memory |
| 1. Core patterns | 3–8 | Topics 02–12 | You solve a random Medium from these topics in ≤ 30 min |
| 2. Advanced patterns | 9–12 | Topics 13–22 | You solve a Medium in ≤ 25 min and a Hard in ≤ 45 min (with hints at most once) |
| 3. Interview mode | 13–16 | Mocks, behavioral, system design | 8+ mocks with "hire" self-scores, story bank done |
| 4. Apply & maintain | 17+ | Applications, referrals, 1 contest/week | Recruiter screens booked |

---

## Phase 0 — Foundations (weeks 1–2)

> Complete beginner? Spend 2–4 weeks on [`00-start-here`](../00-start-here/) first: setup, C++ basics,
> how online judges work, then the [first 100 problems](../00-start-here/05-first-100-problems.md). Come back here once
> you've solved ~50 of them.

| Day | Do |
|---|---|
| 1–2 | Read [`dsa/01-complexity-and-cpp-stl`](../dsa/01-complexity-and-cpp-stl/). Type out `stl-cheatsheet.cpp` yourself, then run it. |
| 3–4 | Big-O drills: for each constraint size, name the complexity you can afford (table in topic 01). |
| 5–7 | Finish the leftover **Assiut newcomers sheets** in [`competitive-programming/assiut-newcomers-sheet`](../competitive-programming/assiut-newcomers-sheet/): loops, arrays, strings, functions. |
| 8–14 | Codeforces 800–1000 rated: 30 problems. Make a Codeforces account and do 1 virtual Div. 3/4 contest. |

## Phase 1 — Core patterns (weeks 3–8)

Per topic: read the README → solve every problem yourself (timer on, 25 min max before peeking) → compare with the
solution file → answer the README's Interview Q&A out loud → re-solve the ones you missed after 3 days and again after 7.

| Week | Topics |
|---|---|
| 3 | [02 Arrays & Hashing](../dsa/02-arrays-and-hashing/), [03 Two Pointers](../dsa/03-two-pointers/) |
| 4 | [04 Sliding Window](../dsa/04-sliding-window/), [05 Stack](../dsa/05-stack-and-monotonic-stack/) |
| 5 | [06 Binary Search](../dsa/06-binary-search/), [07 Linked List](../dsa/07-linked-list/) |
| 6 | [08 Trees](../dsa/08-trees/), [09 Tries](../dsa/09-tries/) |
| 7 | [10 Heaps](../dsa/10-heaps-and-priority-queue/), [11 Backtracking](../dsa/11-backtracking/) |
| 8 | [12 Graphs](../dsa/12-graphs/) + **review week**: 15 random problems from weeks 3–7 |

Contest track: 1 Codeforces round per week (Div. 2/3) + upsolve 1 problem above your level after each.

## Phase 2 — Advanced patterns (weeks 9–12)

| Week | Topics |
|---|---|
| 9 | [13 Advanced Graphs](../dsa/13-advanced-graphs/), [17 Intervals](../dsa/17-intervals/) |
| 10 | [14 DP 1D](../dsa/14-dynamic-programming-1d/), [16 Greedy](../dsa/16-greedy/) |
| 11 | [15 DP 2D](../dsa/15-dynamic-programming-2d/), [18 Bit Manipulation](../dsa/18-bit-manipulation/) |
| 12 | [19 Math](../dsa/19-math-and-number-theory/), [20 Strings](../dsa/20-strings/), [21 Range Queries](../dsa/21-range-queries/), [22 Design](../dsa/22-design/) |

Contest track: learn the matching [`cp-templates`](../cp-templates/) (DSU, Dijkstra, segment tree, modint) and use them in contests.
Target Codeforces rating at the end of phase 2: **1400+** (Specialist).

## Phase 3 — Interview mode (weeks 13–16)

| Week | Do |
|---|---|
| 13 | Read [`interview/01`](../interview/01-google-hiring-process.md) and [`02`](../interview/02-coding-interview-framework.md). Do every problem from now on **in a plain editor/Google Doc, no autocomplete, talking out loud**. |
| 13–14 | Build the 8-story bank with [`interview/03-behavioral-googleyness.md`](../interview/03-behavioral-googleyness.md). |
| 14 | System design basics: [`interview/04-system-design.md`](../interview/04-system-design.md) (essential for L4+, still useful for L3). |
| 14–15 | CS fundamentals: [`interview/05-cs-fundamentals-qa.md`](../interview/05-cs-fundamentals-qa.md). |
| 13–16 | **2 mocks per week** using [`interview/07-mock-interview-plan.md`](../interview/07-mock-interview-plan.md). |
| 16 | Resume final pass: [`interview/06-resume-and-application.md`](../interview/06-resume-and-application.md). |

## Phase 4 — Apply & maintain (week 17+)

* Apply on careers.google.com to roles that match your level and location; ask for referrals (template in `interview/06`).
* Keep 1 contest and 10 mixed problems a week so you don't lose speed while you wait for interviews.
* The week before an interview: [`interview/08-final-week-checklist.md`](../interview/08-final-week-checklist.md).

---

## Daily routine (weekday, ~3 h)

1. **10 min** — revise yesterday's missed problem from memory.
2. **2 h** — 2–3 new problems from the current topic, timed.
3. **30 min** — write the "Idea" line for each in your own words in the tracker below; read one Interview Q&A.
4. **20 min** — one spaced-repetition re-solve (from 3 or 7 days ago).

## Progress tracker

Copy [`progress-tracker.md`](progress-tracker.md) and tick things off as you go.
