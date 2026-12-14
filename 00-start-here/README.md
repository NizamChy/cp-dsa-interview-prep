# Start here

Welcome. If you are new to programming problems, this is the first page to read.
It explains what this repo is for, the words people use, and the order to read things in.

You do **not** need to know anything yet. You only need a computer (or even just a browser), about
1–3 hours a day, and patience.

---

## 1. Three words you will hear a lot

### DSA = Data Structures and Algorithms

* A **data structure** is a way to store data so that some jobs become fast.
  Example: a phone book sorted by name. Finding "Rahim" is fast because you can jump to "R".
* An **algorithm** is a step-by-step recipe that solves a problem.
  Example: "open the book in the middle; if the name you want comes earlier, go to the left half; repeat."
  That recipe is called **binary search**.

DSA is the "grammar" of problem solving. Arrays, stacks, queues, hash maps, trees, graphs, sorting,
binary search, recursion and dynamic programming are all DSA topics. You will learn them one by one in [`dsa/`](../dsa/).

### Competitive programming (CP)

CP is a sport. A website gives you a problem, for example:

> "You get `n` numbers. Print the largest sum of two different numbers."

You write a program, submit it, and a computer called the **judge** runs your program on secret tests.
Within seconds it says **Accepted** (all tests passed) or tells you what went wrong.
In a **contest**, many people solve the same problems at the same time, and you get a **rating** that goes up or down.

Popular CP websites: Codeforces, AtCoder, CodeChef, LeetCode (for interview-style problems), CSES (a fixed problem list).
Bangladesh has a strong CP culture: university contests, the NCPC, and the ICPC Dhaka Regional.

### The Google coding interview

A Google software engineer (SWE) interview has several rounds. Most of them are **coding rounds**:
an engineer gives you a problem, and you have about 45 minutes to

1. understand it and ask questions,
2. explain an idea and how fast it is,
3. write clean code (in a plain doc or editor, no autocomplete, no running it),
4. test it by hand and fix bugs.

There are also **behavioral** questions ("tell me about a time you disagreed with a teammate").
For more senior roles there is **system design** ("design a URL shortener"). The full picture is in
[`interview/`](../interview/).

---

## 2. How these three fit together

```
        DSA  (the knowledge)
       /    \
      v      v
   CP         Interview problems
 (speed,       (communication,
  accuracy,     clean code,
  under a       explaining trade-offs)
  timer)
```

* **DSA is required for both.** You can't pass a Google coding round without knowing arrays, hashing,
  two pointers, trees, graphs, and basic dynamic programming.
* **CP is useful but not required for Google.** It trains you to think fast and write correct code
  under pressure. A good Codeforces rating also looks nice on a resume. But many Google engineers never did CP.
* **Interview practice is a different skill.** In CP only the judge "sees" you. In an interview, a human
  watches you think. You must talk, explain, and write readable code. You practise this on purpose in Phase 3 of the roadmap.

> **Honest summary:** For a Google job, interview-style DSA practice is the core. CP is a great training
> ground and a strong bonus, especially early in your journey. This repo trains both, in parallel.

---

## 3. What is in this repo

| Folder | What it is | When you use it |
|---|---|---|
| [`00-start-here/`](./) | This beginner on-ramp: setup, C++ basics, how judges work, how to think, first 100 problems, FAQ | **Week 0–2** |
| [`resources/`](../resources/) | The best free websites, books and YouTube channels | Whenever you need more |
| [`roadmap/`](../roadmap/) | Week-by-week plan from zero to applying, plus a progress tracker | Read once now, then weekly |
| [`dsa/`](../dsa/) | One folder per interview pattern: notes, a template, and tested solutions | Weeks 1–12 |
| [`cp-templates/`](../cp-templates/) | Ready-made contest code (DSU, segment tree, …), each with tests | After you know the topic |
| [`competitive-programming/`](../competitive-programming/) | Real contest and practice-sheet solutions | When you want to compare with your code |
| [`interview/`](../interview/) | Google hiring process, behavioral, system design, resume, mock plan | Weeks 13–16 |

Every `.cpp` file in `00-start-here/`, `dsa/` and `cp-templates/` is compiled and **run** by CI
(an automatic checker on GitHub). So the code here really works. You can copy it with confidence.

---

## 4. Read in this order

Tick each one when you finish it.

- [ ] **[01-setup.md](01-setup.md)** — install a C++ compiler (or use an online one), run your first program, make accounts.
- [ ] **[02-cpp-basics.md](02-cpp-basics.md)** — the C++ you need, with runnable examples in [`code/`](code/).
- [ ] **[03-how-online-judges-work.md](03-how-online-judges-work.md)** — verdicts, time limits, how to debug a wrong answer.
- [ ] **[04-problem-solving-method.md](04-problem-solving-method.md)** — a step-by-step way to attack any problem, with 3 full examples.
- [ ] **[05-first-100-problems.md](05-first-100-problems.md)** — your first ~100 problems, easiest first. Start solving on day 2 or 3.
- [ ] **[06-faq.md](06-faq.md)** — honest answers to common questions (language, rating, degree, consistency…).
- [ ] **[`../roadmap/README.md`](../roadmap/README.md)** — now follow the main plan, starting with Phase 0.

A good first two weeks:

| Days | Do |
|---|---|
| 1 | Read this page and `01-setup.md`. Get "Hello, World!" running. Make a Codeforces account. |
| 2–4 | Read `02-cpp-basics.md`. Type out (don't copy-paste) each file in `code/` and run it. Solve problems 1–10 from the list. |
| 5 | Read `03` and `04`. Solve problems 11–20. |
| 6–14 | Solve 4–6 problems a day from the list. Read `06-faq.md` when you feel stuck or unsure. |

---

## 5. Rules that will save you months

1. **Type the code yourself.** Copy-paste teaches your hands nothing.
2. **Try for 20–40 minutes before you look at hints.** Struggle is where learning happens. But don't stay stuck for a whole day either.
3. **After you read a solution, close it and write it again from memory** the next day.
4. **Keep a small notebook** (paper or a file): "problem → key idea in one line → my mistake".
5. **Consistency beats intensity.** 1 hour every day is far better than 10 hours one Saturday and nothing after.
6. **Don't compare yourself with others.** Compare yourself with you from last month.

Ready? Go to **[01-setup.md](01-setup.md)**.
