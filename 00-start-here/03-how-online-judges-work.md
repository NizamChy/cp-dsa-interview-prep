# 03 — How online judges work

An **online judge** (OJ) is a website that runs your code on secret tests and tells you if it is correct.
Codeforces, AtCoder, LeetCode, CSES, beecrowd and Toph are all online judges.

This page explains what happens after you press **Submit**, what each result means, how to know *before*
submitting if your idea is fast enough, and what to do when you get "Wrong answer".

---

## 1. What happens when you submit

1. The judge **compiles** your code (with a compiler and version you choose, e.g. *GNU G++17*).
2. It runs your program on test 1, gives it the test's input through **standard input** (`cin`), and captures what
   you print to **standard output** (`cout`).
3. It compares your output with the correct output. Most judges ignore extra spaces or newlines at the end of lines,
   but **not** extra words. Some problems have a special checker (e.g. "any valid answer" or "absolute error ≤ 10⁻⁶").
4. If test 1 passes, it goes on to test 2, and so on. It stops at the first failed test.

Your program must **not** print prompts like `"Enter n:"`, must **not** wait for a key press at the end, and must
read input exactly in the order the problem gives it.

---

## 2. Verdicts (results)

| Verdict | Short | Meaning | Usual causes |
|---|---|---|---|
| **Accepted** | AC | All tests passed. | — |
| **Wrong Answer** | WA | Your output was different on some test. | Wrong idea, missed edge case, overflow, wrong output format, not resetting variables between test cases |
| **Time Limit Exceeded** | TLE | Your program was too slow (or never stopped). | Algorithm too slow for the constraints, infinite loop, slow input/output, waiting for input that never comes |
| **Memory Limit Exceeded** | MLE | Your program used too much memory. | Arrays far too big, vector growing forever, too deep recursion with big local data |
| **Runtime Error** | RE | Your program crashed. | Index out of bounds, division by zero, stack overflow from endless recursion, `main` not returning 0 |
| **Compilation Error** | CE | It did not compile. | Typo, wrong language chosen (e.g. C instead of C++), header that only exists on your machine |

Codeforces-specific words:
* **Pretests passed** — during a contest, your code passed a *small* set of tests. The full tests run after the contest
  ("system testing"). You can still fail then. So be careful, not just fast.
* **Hacked** — in some rounds other contestants can read your code and submit a test that breaks it.
* **Idleness limit exceeded** — usually in interactive problems: your program waited for input or forgot to flush output.

On Codeforces, the verdict tells you **which test** failed ("Wrong answer on test 3"). Test 1 is usually the sample
from the statement. So "WA on test 1" means your output differs from the sample — check it locally first!

---

## 3. Constraints tell you the algorithm

Every problem says something like:

> Time limit: 1 second · Memory limit: 256 megabytes
> 1 ≤ n ≤ 2·10⁵, 1 ≤ aᵢ ≤ 10⁹

This is the most useful hint in the whole statement. The rule of thumb:

> **A judge runs roughly 10⁸ (one hundred million) simple operations per second in C++.**

("Simple" = an addition, a comparison, an array access. It is a rough guide, not a law: 2–5 × 10⁸ often passes,
10⁹ almost never does.)

So: count how many steps your idea takes for the **largest** `n`, and compare with ~10⁸.

| Largest `n` | Complexity that fits in ~1 s | Typical idea |
|---|---|---|
| n ≤ 10 | O(n!) | try all orders (permutations) |
| n ≤ 20 | O(2ⁿ · n) | try all subsets |
| n ≤ 500 | O(n³) | three nested loops |
| n ≤ 5 000 | O(n²) | two nested loops |
| n ≤ 10⁶ | O(n log n) or O(n) | sort, binary search, two pointers, prefix sums, hashing |
| n ≤ 10⁹ … 10¹⁸ | O(log n) or O(1) | math formula, binary search on the answer |

**Example.** `n = 2·10⁵`. Two nested loops = n² = 4·10¹⁰ steps = ~400 seconds. TLE for sure.
Sorting = n log n ≈ 2·10⁵ × 18 ≈ 3.6·10⁶ steps = a few milliseconds. 

"O(n²)" is **Big-O notation**: it describes how the number of steps grows with `n`, ignoring small constant factors.
It's explained properly in [`dsa/01-complexity-and-cpp-stl`](../dsa/01-complexity-and-cpp-stl/).

**Values matter too.** `aᵢ ≤ 10⁹` and `n ≤ 2·10⁵` means a sum can reach 2·10¹⁴ → you need `long long`.

**Memory.** 256 MB holds about 6·10⁷ `int`s (4 bytes each) or 3·10⁷ `long long`s. An `int` array of size 10⁷ (40 MB)
is fine; a 2D array `int a[100000][100000]` (40 GB) is not.

---

## 4. Fast input/output

`cin`/`cout` are a bit slow by default because they stay in sync with C's `scanf`/`printf`. Add these two lines at the
start of `main` and they become as fast as `scanf`:

```cpp
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ...
}
```

And print newlines with `'\n'`, **not** `endl`. `endl` also "flushes" the output (forces it to be written right now),
which is slow when you print 10⁵ lines.

After these lines, don't mix `cin` with `scanf` or `cout` with `printf` in the same program.

> Exception: in **interactive** problems, you *must* flush after each output (`cout << x << endl;` or `cout.flush()`).
> The statement will tell you.

---

## 5. Multiple test cases

Most modern problems look like this:

```
Input
3          <- t, the number of test cases
2          <- test 1: n
5 7        <-          the array
1          <- test 2
4
3          <- test 3
1 2 3
```

Often the statement adds: *"It is guaranteed that the sum of n over all test cases does not exceed 2·10⁵."*
That means your total work is about 2·10⁵ — so an O(n) or O(n log n) solution per test is fine, even if `t` is large.

```cpp
int t;
cin >> t;
while (t--) {
    int n;
    cin >> n;
    vector<int> a(n);          // created fresh for each test -> no leftovers
    for (int& x : a) cin >> x;
    // ... solve and print ONE answer ...
}
```

Two traps:
* **Not resetting** global arrays/counters between test cases. Data from test 1 leaks into test 2 → WA on test 2.
* **Clearing a huge array every test.** `memset` of a 10⁶ array for each of 10⁴ tests is 10¹⁰ steps → TLE.
  Clear only the first `n` elements, or use a vector sized `n`.

---

## 6. How to debug a Wrong Answer

Work through this list **in order**. Most WAs are found in steps 1–4.

1. **Re-read the statement**, slowly. Especially the output format, and words like "distinct", "at most", "modulo".
2. **Check overflow.** Any sum or product that can pass 2·10⁹? Use `long long`. Multiply as `1LL * a * b`.
3. **Check edge cases** by hand:
   * smallest input: `n = 1`, `n = 0` if allowed, empty string;
   * all elements equal; already sorted; sorted in reverse;
   * largest values (10⁹, 10¹⁸); negative numbers; zero;
   * answer is "impossible" / `-1`.
4. **Check resets** between test cases, and that you read *all* the input even when you can answer early
   (if you `break` out of reading, the next test reads leftover numbers).
5. **Stress test** — the most powerful tool:
   1. Write a **brute force**: a slow solution that is *obviously* correct (try everything).
   2. Write a **generator** that makes small random inputs.
   3. Run both solutions on thousands of random inputs and stop at the first difference.
   4. Now you have a small failing input. Trace it by hand.

   [`code/07-stress-test.cpp`](code/07-stress-test.cpp) does this inside one file: it compares a buggy fast solution
   with a brute force and finds the bug automatically. In a real contest you use three separate programs and a
   small script (Linux/macOS/Git Bash):

   ```bash
   g++ -O2 -o sol sol.cpp && g++ -O2 -o brute brute.cpp && g++ -O2 -o gen gen.cpp
   for i in $(seq 1 1000); do
       ./gen $i > in.txt                 # $i is the random seed
       ./sol   < in.txt > out1.txt
       ./brute < in.txt > out2.txt
       if ! cmp -s out1.txt out2.txt; then
           echo "Different on seed $i"; cat in.txt; break
       fi
   done
   ```
   and a generator like:
   ```cpp
   #include <bits/stdc++.h>
   using namespace std;
   int main(int argc, char* argv[]) {
       mt19937 rng(atoi(argv[1]));           // seed from the command line
       int n = rng() % 6 + 1;                // SMALL tests are easy to trace by hand
       cout << n << '\n';
       for (int i = 0; i < n; i++) cout << (int)(rng() % 11) - 5 << ' ';   // values -5..5
       cout << '\n';
   }
   ```
6. **Print debug output** to `cerr` (not `cout`): `cerr << "i=" << i << " sum=" << sum << '\n';`.
   Most judges ignore `cerr`, but remove it anyway — it costs time.

**Runtime Error?** Compile at home with `-fsanitize=address,undefined` (Linux/macOS) or `-D_GLIBCXX_DEBUG` (any OS);
see [01-setup.md](01-setup.md#extra-flags-for-finding-bugs-use-at-home-not-for-speed). They point to the exact line.

**TLE?** Recount your complexity with the *largest* input. Check for an accidental O(n) inside a loop
(e.g. `v.erase(v.begin())`, `s = s + c` copying a long string, `count(...)` inside a loop) and for missing fast IO.

---

## 7. How to read an editorial

An **editorial** is the official explanation of a contest's solutions, published after the contest
(on Codeforces, look for the "Tutorial" link on the contest page).

1. **Struggle first.** At least 30–45 minutes of real effort. Otherwise the solution won't stick.
2. **Read only the first hint or paragraph**, close it, and try again for 15 minutes. Many editorials have hidden hints.
3. If still stuck, read the full idea — but **not the code**.
4. **Write the code yourself.** If it fails, then compare with the editorial's code.
5. Write one line in your notebook: *"Key idea I missed: …"*. This is how you collect patterns.
6. Ask: *what in the statement should have made me think of this idea?* (e.g. "`n ≤ 20` → try all subsets").

---

## 8. Upsolving

**Upsolving** = solving, after the contest, the problems you couldn't solve during it.
It is where most of your improvement comes from — far more than the contest itself.

A simple rule: **after every contest, upsolve at least one problem you didn't solve**, ideally the
first one just above your level. If you solved A and B, upsolve C (and maybe D).

Codeforces also has **virtual contests**: you take a past contest at any time, with a timer, as if it were live.
Great when the live time is inconvenient (many Codeforces rounds start at 8:35 PM Bangladesh time — fine — but some
are late at night).

---

**Next:** **[04-problem-solving-method.md](04-problem-solving-method.md)**.
