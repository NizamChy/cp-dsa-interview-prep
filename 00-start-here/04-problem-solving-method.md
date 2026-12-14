# 04 — How to solve a problem you have never seen

Beginners often read a problem and immediately start typing. Then they get stuck, or get Wrong Answer, and don't know why.
Good problem solvers follow a **method**. It feels slow at first. It becomes fast and automatic with practice —
and it is almost exactly what a Google interviewer wants to see you do out loud.

---

## The 7-step method

### Step 1 — Read the whole statement, twice
First read for the story. Second read for the details. Underline:
* **what is given** (input),
* **what is asked** (output),
* **the rules** (what is allowed, what is not),
* small words that change everything: *distinct*, *at most*, *at least*, *non-empty*, *subsequence* vs *substring*, *modulo 10⁹+7*.

### Step 2 — Rewrite the task in one sentence
"Given numbers, find the smallest number of +1 operations so the list never goes down."
If you can't say it in one sentence, you haven't understood it yet. Go back to step 1.

### Step 3 — Work the samples by hand
Take the sample input and get the sample output **on paper**, step by step, without code.
Then make up **one more tiny example** yourself and solve it by hand too. This is where most ideas appear.

### Step 4 — Read the constraints and set a budget
Look at the largest `n` and the time limit. Using the table in
[03-how-online-judges-work.md](03-how-online-judges-work.md#3-constraints-tell-you-the-algorithm),
decide what complexity you can afford (e.g. `n ≤ 2·10⁵` → O(n log n) or better).
Also check: can the answer or any sum pass 2·10⁹? → `long long`.

### Step 5 — Start with the brute force, then improve
Ask: *"What is the simplest correct way, even if it's slow?"* (Try all pairs? All subsets? Simulate every step?)
Then compare its cost with your budget.
* If it fits → just code it. Many easy problems **are** the brute force.
* If not → look for **what work is repeated**, or **a pattern in the answers** of small cases.
  Common tricks: sort first; keep a running total/maximum; use a formula; count with an array or map; two pointers.

### Step 6 — Test the idea before coding
Run your idea by hand on the samples **and** on edge cases: `n = 1`, all equal, the largest values, the "impossible" case.
It is much cheaper to find a bug in your head than in code.

### Step 7 — Code it cleanly, test, then submit
* Use clear names (`moves`, `best`, not `x1`, `tmp2`).
* Run the samples locally (from a file — see [01-setup.md](01-setup.md#reading-input-from-a-file-important)).
* Try your edge cases.
* Submit. If you get WA/TLE, follow the debugging checklist in [page 03](03-how-online-judges-work.md#6-how-to-debug-a-wrong-answer).

> **In an interview** the steps are the same, but you **say them out loud**: repeat the problem, ask clarifying
> questions (step 1–2), walk through an example (3), state the brute force and its Big-O (5), improve it, then
> code and test by hand (6–7). See [`interview/02-coding-interview-framework.md`](../interview/02-coding-interview-framework.md).

---

## Worked example 1 — Watermelon (Codeforces 4A)

Link: <https://codeforces.com/problemset/problem/4/A>

**Step 1–2 (in my own words):** A watermelon weighs `w` kilos (1 ≤ w ≤ 100). Two friends want to cut it into two parts
so that **each part weighs an even number of kilos** (and each part is positive). Print `YES` if possible, else `NO`.

**Step 3 (samples by hand):** `w = 8` → `2 + 6` (both even) → `YES`. ✓ matches the sample.
My own examples:
* `w = 7`: any split has one odd part (odd + even = odd). → `NO`.
* `w = 4`: `2 + 2` → `YES`.
* `w = 2`: the only split is `1 + 1`. Both odd! → `NO`.   ← the trap!
* `w = 1`: can't even split into two positive parts → `NO`.

**Step 4 (constraints):** `w ≤ 100`. Anything works. No overflow.

**Step 5 (brute force):** try every split `i + (w - i)` for `i = 1 .. w-1` and check both even. That's at most
99 checks — totally fine. But the examples already showed a pattern:
* odd `w` → always `NO` (two evens always add up to an even number);
* even `w` → `2 + (w - 2)` works, **unless** `w - 2 = 0`, i.e. `w = 2`.

So the answer is: **`YES` exactly when `w` is even and `w > 2`.**

**Step 6 (test the idea):** 8 → YES ✓, 7 → NO ✓, 4 → YES ✓, 2 → NO ✓, 1 → NO ✓, 100 → YES ✓.

**Step 7 (code):**
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int w;
    cin >> w;
    if (w % 2 == 0 && w > 2) cout << "YES\n";
    else cout << "NO\n";
    return 0;
}
```

**Lesson:** the "obvious" answer (`w` even → YES) fails on `w = 2`. This is the most common Wrong Answer on this
problem.  **Always try the smallest inputs.**

---

## Worked example 2 — Theatre Square (Codeforces 1A)

Link: <https://codeforces.com/problemset/problem/1/A>

**Step 1–2:** A rectangular square is `n × m` metres. We cover it with square stones of size `a × a`.
Stones can't be broken, they may stick out past the edge, and their sides must be parallel to the square's sides.
Find the **minimum number of stones**. Constraints: `1 ≤ n, m, a ≤ 10⁹`.

**Step 3 (sample by hand):** `n = 6, m = 6, a = 4`. Along the 6 m side, one stone covers 4 m, so we need 2 stones
(4 + 4 = 8 ≥ 6). Same for the other side: 2. Total `2 × 2 = 4`. ✓ matches the sample output `4`.

**Step 5 (idea):** The two directions are independent.
* stones needed along `n` = the smallest `k` with `k·a ≥ n` = **ceil(n / a)**;
* same along `m`: **ceil(m / a)**;
* answer = ceil(n / a) × ceil(m / a).

How do we compute ceil with integers? `(n + a - 1) / a`.
Check: `n = 6, a = 4` → `(6 + 3) / 4 = 9 / 4 = 2` ✓. `n = 8, a = 4` → `11 / 4 = 2` ✓ (exactly fits, no extra stone).

**Step 4 (constraints → types!):** With `n = m = 10⁹` and `a = 1`, the answer is `10⁹ × 10⁹ = 10¹⁸`.
That does **not** fit in `int` (max ≈ 2.1·10⁹). It fits in `long long` (max ≈ 9.2·10¹⁸). So **everything is `long long`**.

**Step 6 (edge cases):** `1 1 1` → 1 ✓. `a` bigger than both sides, e.g. `2 1 5` → 1 × 1 = 1 ✓.
`7 3 2` → ceil(3.5) = 4, ceil(1.5) = 2 → 8 ✓.

**Step 7 (code):**
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, m, a;
    cin >> n >> m >> a;
    long long across = (n + a - 1) / a;
    long long down   = (m + a - 1) / a;
    cout << across * down << '\n';
    return 0;
}
```

**Lessons:** (1) Use integer ceiling, not `ceil((double)n / a)` — doubles can round badly for huge numbers.
(2) **Read the constraints for types**, not just for speed. This is the #1 reason beginners fail this problem.

---

## Worked example 3 — Increasing Array (CSES 1094)

Link: <https://cses.fi/problemset/task/1094>

**Step 1–2:** We get an array of `n` integers. In one move we can **increase** any one element by 1.
Find the minimum number of moves so the array becomes **non-decreasing** (each element ≥ the one before it).
Constraints: `1 ≤ n ≤ 2·10⁵`, `1 ≤ xᵢ ≤ 10⁹`.

**Step 3 (sample by hand):** `3 2 5 1 7`.
* `3` is fine (it's first).
* `2 < 3` → raise it to 3. **1 move.** Array: `3 3 5 1 7`.
* `5 ≥ 3` → fine.
* `1 < 5` → raise it to 5. **4 moves.** Array: `3 3 5 5 7`.
* `7 ≥ 5` → fine.

Total `1 + 4 = 5`. ✓ matches the sample.

**Step 5 (idea):** what I just did by hand *is* the algorithm. Walk left to right and remember the largest value so far
(`best`). If the current element is smaller than `best`, it must be raised to exactly `best` (raising it more would
only cost more now and make later elements need more too). The cost is `best - x`. Otherwise it becomes the new `best`.

Why can't we do better? Each element must end up ≥ every element before it, and elements can only go **up** — so the
final value of `xᵢ` is at least the maximum of everything before it. Our greedy reaches exactly that minimum for
every element. This kind of argument ("each choice is forced / the cheapest possible") is how you **prove a greedy**.

**Step 4 (budget and types):** One pass = O(n) = 2·10⁵ steps. Very fast.
But the answer: `n = 2·10⁵` elements, each might need up to ~10⁹ moves → up to ~2·10¹⁴. **`long long`.**

**Step 6 (edge cases):** `n = 1` → 0. Already sorted `1 2 3` → 0. Strictly decreasing `5 4 3 2 1` → 1+2+3+4 = 10.
`10⁹ 1 1 1` → 3 × (10⁹ − 1) = 2 999 999 997 (> `INT_MAX`, so `int` would fail).

**Step 7 (code):**
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n);
    for (auto& v : x) cin >> v;

    long long moves = 0, best = x[0];
    for (int i = 1; i < n; i++) {
        if (x[i] < best) moves += best - x[i];
        else best = x[i];
    }
    cout << moves << '\n';
    return 0;
}
```

---

## All three, tested

The three solutions above are also written as functions with tests (official samples + the edge cases from step 6)
in [`code/06-worked-examples.cpp`](code/06-worked-examples.cpp). This "put the logic in a function and test it"
habit is exactly what you'll do in interviews and in the [`dsa/`](../dsa/) folder.

---

## When you are stuck

Ask yourself these, one at a time:

1. Did I solve **small cases by hand** (n = 1, 2, 3, 4) and write the answers in a table? Do I see a pattern?
2. What is the **brute force**? How slow is it exactly? *Which part* is too slow?
3. Would **sorting** the input help?
4. Can I fix one thing (the first element, the answer, the left end) and handle the rest quickly?
5. Can I **binary search the answer** ("can it be done with X?" is easier than "what's the best X?")?
6. Is this a **known pattern**? (prefix sums, two pointers, greedy, counting, graph, DP…) — the patterns are in [`dsa/`](../dsa/).
7. Did I really use **every** constraint? Weird constraints (like `k ≤ 20`) are clues.

Still stuck after ~40 minutes (for your level)? Read **one** hint, then try again. See [06-faq.md](06-faq.md) for more.

**Next:** **[05-first-100-problems.md](05-first-100-problems.md)** — time to practise.
