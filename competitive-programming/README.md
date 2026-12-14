# Competitive programming solutions

This folder holds my solutions from online judges and training contests: Codeforces, AtCoder,
beecrowd (URI), the Assiut University newcomers sheets, HackerRank and UVa problems from bootcamp
contests, plus a few classic algorithm exercises.

Every file starts with a short header:

```
/*
 * Problem : name of the problem
 * Link    : URL, or "-" when the problem could not be identified
 * Source  : judge / contest / sheet it came from
 * Idea    : the key observation in one or two lines
 * Time    : time complexity
 * Tags    : topic tags
 */
```

Lines marked `// FIX:` are bugs found while the folder was reorganized: wrong answers,
out-of-bounds reads, overflow, uninitialized variables. Each comment explains what changed.
Files named `...-v2.cpp` / `...-v3.cpp` are other attempts at the same problem. They were kept
so the versions can be compared.

Links for training sheets, judges and the bootcamp class notes are in [RESOURCES.md](RESOURCES.md).

## Compile and run

```bash
g++ -std=c++17 -O2 file.cpp -o a && ./a < input.txt
```

For the two C files in `classic-algorithms/`, use `gcc -std=c11 -O2 file.c -o a`.
CI (`scripts/check.sh`) syntax-checks every file in this folder with
`g++ -std=c++17 -fsyntax-only` and `gcc -std=c11 -fsyntax-only`.

## Layout

| Folder | What is in it |
|---|---|
| `codeforces/problemset/` | Codeforces problemset problems, named `<contest><index>-<name>` |
| `codeforces/contests/` | Problems solved during a live Codeforces round |
| `atcoder/` | AtCoder Beginner Contest tasks |
| `beecrowd/` | beecrowd (formerly URI Online Judge) beginner problems |
| `assiut-newcomers-sheet/` | Assiut University newcomers sheets 1 to 5, named `<letter>-<name>` |
| `bootcamp-contests/` | Bootcamp training contests (Codeforces, AtCoder, HackerRank, UVa mix) |
| `classic-algorithms/` | Sorting, Dijkstra, BST traversals, Towers of Hanoi, primes |
| `misc/` | Templates, small experiments, unidentified drafts |

## Study plan: the Codeforces rating ladder (800 → 1900)

The plan uses rating bands. Stay in a band until you solve most problems at its top rating
without hints, then move up. Problem counts are rough targets, not quotas.

### General method (applies at every band)

- **Practice slightly above your level.** Errichto and Colin Galen both suggest solving problems
  about 100 to 300 points above your current rating. Easier problems build speed, but they rarely
  teach anything new.
- **Time-box it.** Give a problem 30 to 60 minutes of real effort. Then read the editorial, close
  it, and write the solution yourself. Note the idea you missed in one line, as the `Idea:` header
  in these files does.
- **Upsolve every contest.** After a rated round, solve the first problem you could not finish
  during the contest. This is where most improvement comes from.
- **Virtual contests.** Once a week, do an old Codeforces round or AtCoder ABC as a virtual
  contest, timed, with no editorial.
- **Keep a log.** Track the problem, the time spent, whether you needed the editorial, and the
  key idea. Review it monthly to see which topics keep beating you.

### 800 → 1200 (Newbie / Pupil): implementation and basic math

- **Topics:**
  - loops, arrays, strings, sorting, simple greedy;
  - brute force over small ranges;
  - parity and divisibility, GCD/LCM, prime checks in O(sqrt n);
  - prefix sums;
  - `long long` overflow awareness.
- **Volume:** about 100 problems rated 800 to 1000, then about 60 rated 1100 to 1200.
- **Resources:**
  - the Assiut newcomers sheets (this folder);
  - the CSES Problem Set "Introductory Problems";
  - AtCoder ABC problems A to C;
  - the USACO Guide Bronze section.

### 1200 → 1600 (Pupil / Specialist): standard techniques

- **Topics:**
  - binary search (including binary search on the answer) and two pointers;
  - sorting with custom comparators;
  - `set`, `map`, `priority_queue`;
  - basic number theory (sieve, modular arithmetic, fast power);
  - constructive problems and greedy proofs;
  - basic DP (knapsack, LIS, grid paths);
  - graph basics: BFS, DFS, connected components.
- **Volume:** about 150 problems rated 1200 to 1500. Solve Div. 2 A to C or Div. 3 A to E in
  most contests.
- **Resources:**
  - CSES "Sorting and Searching", "Dynamic Programming" and "Graph Algorithms" (first half);
  - Codeforces EDU courses: Binary Search, Two Pointers, Prefix Sums;
  - AtCoder ABC problems C to D;
  - USACO Guide Silver.

### 1600 → 1900 (Specialist / Expert): combining ideas

- **Topics:**
  - DSU, Dijkstra, topological sort, trees (DFS order, LCA basics);
  - DP on subsets, intervals and trees;
  - combinatorics (nCr mod p, inclusion-exclusion);
  - segment trees and Fenwick trees;
  - bit manipulation;
  - hashing;
  - harder greedy proofs with exchange arguments.
- **Volume:** about 150 to 200 problems rated 1600 to 1900. Solve Div. 2 D regularly.
- **Resources:**
  - CP-Algorithms (cp-algorithms.com), for each data structure and graph algorithm;
  - Codeforces EDU courses: Segment Tree, Disjoint Sets;
  - CSES "Range Queries" and "Tree Algorithms";
  - AtCoder ABC problems D to F;
  - USACO Guide Gold.

### Links

- CSES Problem Set: https://cses.fi/problemset/
- AtCoder Beginner Contests: https://atcoder.jp/contests/archive?ratedType=1
- USACO Guide: https://usaco.guide/
- CP-Algorithms: https://cp-algorithms.com/
- Codeforces EDU: https://codeforces.com/edu/courses
- Codeforces problemset, filtered by rating: https://codeforces.com/problemset?order=BY_RATING_ASC
- Errichto (practice advice): https://www.youtube.com/@Errichto
- Colin Galen (practice advice): https://www.youtube.com/@ColinGalen

## Index of solutions

Rows whose problem has no link are exercises, templates or files whose problem could not be
identified with confidence (those keep a neutral name).

### `codeforces/problemset/` (35)

| File | Problem | Source | Tags |
|---|---|---|---|
| [0001A-theatre-square.cpp](codeforces/problemset/0001A-theatre-square.cpp) | [Theatre Square (CF 1A)](https://codeforces.com/problemset/problem/1/A) | Codeforces problemset | math |
| [0004A-watermelon.cpp](codeforces/problemset/0004A-watermelon.cpp) | [Watermelon (CF 4A)](https://codeforces.com/problemset/problem/4/A) | Codeforces problemset | math |
| [0025A-iq-test.cpp](codeforces/problemset/0025A-iq-test.cpp) | [IQ test (CF 25A)](https://codeforces.com/problemset/problem/25/A) | Codeforces problemset | brute force |
| [0058A-chat-room.cpp](codeforces/problemset/0058A-chat-room.cpp) | [Chat room (CF 58A)](https://codeforces.com/problemset/problem/58/A) | Codeforces problemset | strings, greedy |
| [0071A-way-too-long-words.cpp](codeforces/problemset/0071A-way-too-long-words.cpp) | [Way Too Long Words (CF 71A)](https://codeforces.com/problemset/problem/71/A) | Codeforces problemset | strings |
| [0096A-football.cpp](codeforces/problemset/0096A-football.cpp) | [Football (CF 96A)](https://codeforces.com/problemset/problem/96/A) | Codeforces problemset | strings |
| [0110A-nearly-lucky-number.cpp](codeforces/problemset/0110A-nearly-lucky-number.cpp) | [Nearly Lucky Number (CF 110A)](https://codeforces.com/problemset/problem/110/A) | Codeforces problemset | implementation |
| [0116A-tram.cpp](codeforces/problemset/0116A-tram.cpp) | [Tram (CF 116A)](https://codeforces.com/problemset/problem/116/A) | Codeforces problemset | implementation |
| [0118A-string-task.cpp](codeforces/problemset/0118A-string-task.cpp) | [String Task (CF 118A)](https://codeforces.com/problemset/problem/118/A) | Codeforces problemset | strings |
| [0122A-lucky-division.cpp](codeforces/problemset/0122A-lucky-division.cpp) | [Lucky Division (CF 122A)](https://codeforces.com/problemset/problem/122/A) | Codeforces problemset | number theory, brute force |
| [0133A-hq9-plus.cpp](codeforces/problemset/0133A-hq9-plus.cpp) | [HQ9+ (CF 133A)](https://codeforces.com/problemset/problem/133/A) | Codeforces problemset | implementation |
| [0158A-next-round.cpp](codeforces/problemset/0158A-next-round.cpp) | [Next Round (CF 158A)](https://codeforces.com/problemset/problem/158/A) | Codeforces problemset | implementation |
| [0158B-taxi.cpp](codeforces/problemset/0158B-taxi.cpp) | [Taxi (CF 158B)](https://codeforces.com/problemset/problem/158/B) | Codeforces problemset | greedy |
| [0160A-twins.cpp](codeforces/problemset/0160A-twins.cpp) | [Twins (CF 160A)](https://codeforces.com/problemset/problem/160/A) | Codeforces problemset | greedy, sorting |
| [0281A-word-capitalization.cpp](codeforces/problemset/0281A-word-capitalization.cpp) | [Word Capitalization (CF 281A)](https://codeforces.com/problemset/problem/281/A) | Codeforces problemset | strings |
| [0282A-bit-plus-plus.cpp](codeforces/problemset/0282A-bit-plus-plus.cpp) | [Bit++ (CF 282A)](https://codeforces.com/problemset/problem/282/A) | Codeforces problemset | implementation |
| [0318A-even-odds.cpp](codeforces/problemset/0318A-even-odds.cpp) | [Even Odds (CF 318A)](https://codeforces.com/problemset/problem/318/A) | Codeforces problemset | math |
| [0339A-helpful-maths.cpp](codeforces/problemset/0339A-helpful-maths.cpp) | [Helpful Maths (CF 339A)](https://codeforces.com/problemset/problem/339/A) | Codeforces problemset | sorting, strings |
| [0443A-anton-and-letters.cpp](codeforces/problemset/0443A-anton-and-letters.cpp) | [Anton and Letters (CF 443A)](https://codeforces.com/problemset/problem/443/A) | Codeforces problemset | strings |
| [0451A-game-with-sticks.cpp](codeforces/problemset/0451A-game-with-sticks.cpp) | [Game With Sticks (CF 451A)](https://codeforces.com/problemset/problem/451/A) | Codeforces problemset | games |
| [0469A-i-wanna-be-the-guy.cpp](codeforces/problemset/0469A-i-wanna-be-the-guy.cpp) | [I Wanna Be the Guy (CF 469A)](https://codeforces.com/problemset/problem/469/A) | Codeforces problemset | sorting |
| [0472A-design-tutorial-learn-from-math.cpp](codeforces/problemset/0472A-design-tutorial-learn-from-math.cpp) | [Design Tutorial: Learn from Math (CF 472A)](https://codeforces.com/problemset/problem/472/A) | Codeforces problemset | math, number theory |
| [0510A-fox-and-snake.cpp](codeforces/problemset/0510A-fox-and-snake.cpp) | [Fox And Snake (CF 510A)](https://codeforces.com/problemset/problem/510/A) | Codeforces problemset | implementation |
| [0520A-pangram.cpp](codeforces/problemset/0520A-pangram.cpp) | [Pangram (CF 520A)](https://codeforces.com/problemset/problem/520/A) | Codeforces problemset | strings |
| [0617A-elephant.cpp](codeforces/problemset/0617A-elephant.cpp) | [Elephant (CF 617A)](https://codeforces.com/problemset/problem/617/A) | Codeforces problemset | math |
| [0706B-interesting-drink.cpp](codeforces/problemset/0706B-interesting-drink.cpp) | [Interesting drink (CF 706B)](https://codeforces.com/problemset/problem/706/B) | Codeforces problemset | binary search, sorting |
| [0768A-oath-of-the-nights-watch.cpp](codeforces/problemset/0768A-oath-of-the-nights-watch.cpp) | [Oath of the Night's Watch (CF 768A)](https://codeforces.com/problemset/problem/768/A) | Codeforces problemset (was newcomer-sheet-1/E.cpp) | sorting |
| [0770A-new-password.cpp](codeforces/problemset/0770A-new-password.cpp) | [New Password (CF 770A)](https://codeforces.com/problemset/problem/770/A) | Codeforces problemset | strings, constructive |
| [0791A-bear-and-big-brother.cpp](codeforces/problemset/0791A-bear-and-big-brother.cpp) | [Bear and Big Brother (CF 791A)](https://codeforces.com/problemset/problem/791/A) | Codeforces problemset | simulation |
| [0977A-wrong-subtraction.cpp](codeforces/problemset/0977A-wrong-subtraction.cpp) | [Wrong Subtraction (CF 977A)](https://codeforces.com/problemset/problem/977/A) | Codeforces problemset | simulation |
| [1353B-two-arrays-and-swaps.cpp](codeforces/problemset/1353B-two-arrays-and-swaps.cpp) | [Two Arrays And Swaps (CF 1353B)](https://codeforces.com/problemset/problem/1353/B) | Codeforces problemset | greedy, sorting |
| [1369B-accuratelee.cpp](codeforces/problemset/1369B-accuratelee.cpp) | [AccurateLee (CF 1369B)](https://codeforces.com/problemset/problem/1369/B) | Codeforces problemset | greedy, strings |
| [1433A-boring-apartments.cpp](codeforces/problemset/1433A-boring-apartments.cpp) | [Boring Apartments (CF 1433A)](https://codeforces.com/problemset/problem/1433/A) | Codeforces problemset | math |
| [1433B-yet-another-bookshelf.cpp](codeforces/problemset/1433B-yet-another-bookshelf.cpp) | [Yet Another Bookshelf (CF 1433B)](https://codeforces.com/problemset/problem/1433/B) | Codeforces problemset | greedy |
| [1554A-cherry.cpp](codeforces/problemset/1554A-cherry.cpp) | [Cherry (CF 1554A)](https://codeforces.com/problemset/problem/1554/A) | Codeforces problemset (was URI-beginner-sheet/1554A_Cherry.cpp) | greedy |

### `codeforces/contests/round-739-div3/` (1)

| File | Problem | Source | Tags |
|---|---|---|---|
| [1560A-dislike-of-threes.cpp](codeforces/contests/round-739-div3/1560A-dislike-of-threes.cpp) | [Dislike of Threes (CF 1560A)](https://codeforces.com/problemset/problem/1560/A) | Codeforces Round 739 (Div. 3), problem A | implementation |

### `beecrowd/` (4)

| File | Problem | Source | Tags |
|---|---|---|---|
| [1002-area-of-a-circle.cpp](beecrowd/1002-area-of-a-circle.cpp) | [Area of a Circle (beecrowd 1002)](https://judge.beecrowd.com/en/problems/view/1002) | beecrowd (URI) beginner | beginner, io |
| [1003-simple-sum.cpp](beecrowd/1003-simple-sum.cpp) | [Simple Sum (beecrowd 1003)](https://judge.beecrowd.com/en/problems/view/1003) | beecrowd (URI) beginner | beginner, io |
| [1004-simple-product.cpp](beecrowd/1004-simple-product.cpp) | [Simple Product (beecrowd 1004)](https://judge.beecrowd.com/en/problems/view/1004) | beecrowd (URI) beginner | beginner, io |
| [1005-average-1.cpp](beecrowd/1005-average-1.cpp) | [Average 1 (beecrowd 1005)](https://judge.beecrowd.com/en/problems/view/1005) | beecrowd (URI) beginner | beginner, io |

### `atcoder/` (6)

| File | Problem | Source | Tags |
|---|---|---|---|
| [abc143a-curtain.cpp](atcoder/abc143a-curtain.cpp) | [Curtain (ABC143 A)](https://atcoder.jp/contests/abc143/tasks/abc143_a) | AtCoder ABC 143 (was newcomer-sheet-1/B.cpp) | math |
| [abc169b-multiplication-2.cpp](atcoder/abc169b-multiplication-2.cpp) | [Multiplication 2 (ABC169 B)](https://atcoder.jp/contests/abc169/tasks/abc169_b) | AtCoder ABC 169 (was URI-beginner-sheet/H.cpp) | math, overflow |
| [abc174a-air-conditioner.cpp](atcoder/abc174a-air-conditioner.cpp) | [Air Conditioner (ABC174 A)](https://atcoder.jp/contests/abc174/tasks/abc174_a) | AtCoder ABC 174 (was newcomer-sheet-1/A.cpp) | beginner |
| [abc211a-blood-pressure.cpp](atcoder/abc211a-blood-pressure.cpp) | [Blood Pressure (ABC211 A)](https://atcoder.jp/contests/abc211/tasks/abc211_a) | AtCoder ABC 211 (was URI-beginner-sheet/At_A.cpp) | math |
| [abc211b-cycle-hit.cpp](atcoder/abc211b-cycle-hit.cpp) | [Cycle Hit (ABC211 B)](https://atcoder.jp/contests/abc211/tasks/abc211_b) | AtCoder ABC 211 (was URI-beginner-sheet/At_B.cpp) | implementation, set |
| [abc213b-booby-prize.cpp](atcoder/abc213b-booby-prize.cpp) | [Booby Prize (ABC213 B)](https://atcoder.jp/contests/abc213/tasks/abc213_b) | AtCoder ABC 213 (was URI-beginner-sheet/ATJ.cpp) | implementation |

### `assiut-newcomers-sheet/sheet-1-data-types-and-conditions/` (24)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-say-hello-with-cpp.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/a-say-hello-with-cpp.cpp) | [Say Hello With C++ (Sheet 1 A)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/A) | Assiut newcomers Sheet #1 (data types, conditions) | io |
| [b-basic-data-types.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/b-basic-data-types.cpp) | [Basic Data Types (Sheet 1 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/B) | Assiut newcomers Sheet #1 (data types, conditions) | io, data types |
| [c-simple-calculator.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/c-simple-calculator.cpp) | [Simple Calculator (Sheet 1 C)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/C) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [d-difference.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/d-difference.cpp) | [Difference (Sheet 1 D)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/D) | Assiut newcomers Sheet #1 (data types, conditions) | math, overflow |
| [e-area-of-a-circle.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/e-area-of-a-circle.cpp) | [Area of a Circle (Sheet 1 E)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/E) | Assiut newcomers Sheet #1 (data types, conditions) | math, io |
| [f-digits-summation.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/f-digits-summation.cpp) | [Digits Summation (Sheet 1 F)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/F) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [g-summation-from-1-to-n.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/g-summation-from-1-to-n.cpp) | [Summation from 1 to N (Sheet 1 G)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/G) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [h-two-numbers.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/h-two-numbers.cpp) | [Two numbers (Sheet 1 H)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/H) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [i-welcome-for-you-with-conditions.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/i-welcome-for-you-with-conditions.cpp) | [Welcome for you with Conditions (Sheet 1 I)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/I) | Assiut newcomers Sheet #1 (data types, conditions) | conditions |
| [j-multiples.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/j-multiples.cpp) | [Multiples (Sheet 1 J)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/J) | Assiut newcomers Sheet #1 (data types, conditions) | conditions, math |
| [k-max-and-min.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/k-max-and-min.cpp) | [Max and Min (Sheet 1 K)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/K) | Assiut newcomers Sheet #1 (data types, conditions) | conditions |
| [l-the-brothers.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/l-the-brothers.cpp) | [The Brothers (Sheet 1 L)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/L) | Assiut newcomers Sheet #1 (data types, conditions) | strings, conditions |
| [m-capital-or-small-or-digit.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/m-capital-or-small-or-digit.cpp) | [Capital or Small or Digit (Sheet 1 M)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/M) | Assiut newcomers Sheet #1 (data types, conditions) | ascii, conditions |
| [n-char.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/n-char.cpp) | [Char (Sheet 1 N)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/N) | Assiut newcomers Sheet #1 (data types, conditions) | ascii |
| [o-calculator.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/o-calculator.cpp) | [Calculator (Sheet 1 O)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/O) | Assiut newcomers Sheet #1 (data types, conditions) | conditions, switch |
| [p-first-digit.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/p-first-digit.cpp) | [First digit ! (Sheet 1 P)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/P) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [q-coordinates-of-a-point.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/q-coordinates-of-a-point.cpp) | [Coordinates of a Point (Sheet 1 Q)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/Q) | Assiut newcomers Sheet #1 (data types, conditions) | conditions, geometry |
| [r-age-in-days.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/r-age-in-days.cpp) | [Age in Days (Sheet 1 R)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/R) | Assiut newcomers Sheet #1 (data types, conditions) | math |
| [s-interval.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/s-interval.cpp) | [Interval (Sheet 1 S)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/S) | Assiut newcomers Sheet #1 (data types, conditions) | conditions |
| [t-sort-numbers.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/t-sort-numbers.cpp) | [Sort Numbers (Sheet 1 T)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/T) | Assiut newcomers Sheet #1 (data types, conditions) | sorting |
| [u-float-or-int.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/u-float-or-int.cpp) | [Float or int (Sheet 1 U)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/U) | Assiut newcomers Sheet #1 (data types, conditions) | data types |
| [v-comparison.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/v-comparison.cpp) | [Comparison (Sheet 1 V)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/V) | Assiut newcomers Sheet #1 (data types, conditions) | conditions |
| [w-mathematical-expression.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/w-mathematical-expression.cpp) | [Mathematical Expression (Sheet 1 W)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/W) | Assiut newcomers Sheet #1 (data types, conditions) | conditions |
| [y-the-last-2-digits.cpp](assiut-newcomers-sheet/sheet-1-data-types-and-conditions/y-the-last-2-digits.cpp) | [The last 2 digits (Sheet 1 Y)](https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/Y) | Assiut newcomers Sheet #1 (was URI-beginner-sheet/mod.cpp) | math, modular arithmetic |

### `assiut-newcomers-sheet/sheet-2-loops/` (34)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-1-to-n.cpp](assiut-newcomers-sheet/sheet-2-loops/a-1-to-n.cpp) | [1 to N (Sheet 2 A)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/A) | Assiut newcomers Sheet #2 (loops) | loops |
| [b-even-numbers.cpp](assiut-newcomers-sheet/sheet-2-loops/b-even-numbers.cpp) | [Even Numbers (Sheet 2 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/B) | Assiut newcomers Sheet #2 (loops) | loops |
| [c-even-odd-positive-and-negative.cpp](assiut-newcomers-sheet/sheet-2-loops/c-even-odd-positive-and-negative.cpp) | [Even, Odd, Positive and Negative (Sheet 2 C)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/C) | Assiut newcomers Sheet #2 (loops) | loops |
| [c-even-odd-positive-and-negative-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/c-even-odd-positive-and-negative-v2.cpp) | [Even, Odd, Positive and Negative (Sheet 2 C), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/C) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/odd_even.cpp) | loops |
| [d-fixed-password.cpp](assiut-newcomers-sheet/sheet-2-loops/d-fixed-password.cpp) | [Fixed Password (Sheet 2 D)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/D) | Assiut newcomers Sheet #2 (loops) | loops |
| [d-fixed-password-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/d-fixed-password-v2.cpp) | [Fixed Password (Sheet 2 D), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/D) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/X.cpp) | loops |
| [e-max.cpp](assiut-newcomers-sheet/sheet-2-loops/e-max.cpp) | [Max (Sheet 2 E)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/E) | Assiut newcomers Sheet #2 (loops) | loops |
| [f-multiplication-table.cpp](assiut-newcomers-sheet/sheet-2-loops/f-multiplication-table.cpp) | [Multiplication table (Sheet 2 F)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/F) | Assiut newcomers Sheet #2 (loops) | loops |
| [f-multiplication-table-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/f-multiplication-table-v2.cpp) | [Multiplication table (Sheet 2 F), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/F) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/E.cpp) | loops |
| [g-factorial.cpp](assiut-newcomers-sheet/sheet-2-loops/g-factorial.cpp) | [Factorial (Sheet 2 G)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/G) | Assiut newcomers Sheet #2 (loops) | loops, math |
| [h-one-prime.cpp](assiut-newcomers-sheet/sheet-2-loops/h-one-prime.cpp) | [One Prime (Sheet 2 H)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/H) | Assiut newcomers Sheet #2 (loops) | number theory, primes |
| [h-one-prime-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/h-one-prime-v2.cpp) | [One Prime (Sheet 2 H), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/H) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/G.cpp) | number theory, primes |
| [i-palindrome.cpp](assiut-newcomers-sheet/sheet-2-loops/i-palindrome.cpp) | [Palindrome (Sheet 2 I)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/I) | Assiut newcomers Sheet #2 (loops) | math, palindrome |
| [j-primes-from-1-to-n.cpp](assiut-newcomers-sheet/sheet-2-loops/j-primes-from-1-to-n.cpp) | [Primes from 1 to n (Sheet 2 J)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/J) | Assiut newcomers Sheet #2 (loops) | primes, nested loops |
| [k-divisors.cpp](assiut-newcomers-sheet/sheet-2-loops/k-divisors.cpp) | [Divisors (Sheet 2 K)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/K) | Assiut newcomers Sheet #2 (loops) | number theory |
| [l-gcd.cpp](assiut-newcomers-sheet/sheet-2-loops/l-gcd.cpp) | [GCD (Sheet 2 L)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/L) | Assiut newcomers Sheet #2 (loops) | number theory, gcd |
| [l-gcd-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/l-gcd-v2.cpp) | [GCD (Sheet 2 L), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/L) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/nn.cpp) | number theory, gcd |
| [m-lucky-numbers.cpp](assiut-newcomers-sheet/sheet-2-loops/m-lucky-numbers.cpp) | [Lucky Numbers (Sheet 2 M)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M) | Assiut newcomers Sheet #2 (loops) | loops, digits |
| [m-lucky-numbers-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/m-lucky-numbers-v2.cpp) | [Lucky Numbers (Sheet 2 M), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/lucky2.cpp) | loops, digits |
| [m-lucky-numbers-v3.cpp](assiut-newcomers-sheet/sheet-2-loops/m-lucky-numbers-v3.cpp) | [Lucky Numbers (Sheet 2 M), third version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/m.cpp) | loops, digits |
| [o-pyramid.cpp](assiut-newcomers-sheet/sheet-2-loops/o-pyramid.cpp) | [Pyramid (Sheet 2 O)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/O) | Assiut newcomers Sheet #2 (loops) | patterns, nested loops |
| [p-shape1.cpp](assiut-newcomers-sheet/sheet-2-loops/p-shape1.cpp) | [Shape1 (Sheet 2 P)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/P) | Assiut newcomers Sheet #2 (loops) | patterns, nested loops |
| [p-shape1-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/p-shape1-v2.cpp) | [Shape1 (Sheet 2 P), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/P) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/k.cpp; same output as p-shape1) | patterns, nested loops |
| [q-digits.cpp](assiut-newcomers-sheet/sheet-2-loops/q-digits.cpp) | [Digits (Sheet 2 Q)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/Q) | Assiut newcomers Sheet #2 (loops) | math, digits |
| [r-sequence-of-numbers-and-sum.cpp](assiut-newcomers-sheet/sheet-2-loops/r-sequence-of-numbers-and-sum.cpp) | [Sequence of Numbers and Sum (Sheet 2 R)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/R) | Assiut newcomers Sheet #2 (loops) | loops |
| [r-sequence-of-numbers-and-sum-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/r-sequence-of-numbers-and-sum-v2.cpp) | [Sequence of Numbers and Sum (Sheet 2 R), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/R) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/R.cpp) | loops |
| [s-sum-of-consecutive-odd-numbers.cpp](assiut-newcomers-sheet/sheet-2-loops/s-sum-of-consecutive-odd-numbers.cpp) | [Sum of Consecutive Odd Numbers (Sheet 2 S)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/S) | Assiut newcomers Sheet #2 (loops) | loops |
| [s-sum-of-consecutive-odd-numbers-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/s-sum-of-consecutive-odd-numbers-v2.cpp) | [Sum of Consecutive Odd Numbers (Sheet 2 S), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/S) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/S.cpp) | loops |
| [t-shape2.cpp](assiut-newcomers-sheet/sheet-2-loops/t-shape2.cpp) | [Shape2 (Sheet 2 T)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/T) | Assiut newcomers Sheet #2 (loops) | patterns, nested loops |
| [u-some-sums.cpp](assiut-newcomers-sheet/sheet-2-loops/u-some-sums.cpp) | [Some Sums (Sheet 2 U; same task as AtCoder ABC083 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/U) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/S_2_U.cpp) | digits, brute force |
| [v-pum.cpp](assiut-newcomers-sheet/sheet-2-loops/v-pum.cpp) | [PUM (Sheet 2 V)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/V) | Assiut newcomers Sheet #2 (was newcomer-sheet-2/S_2_U.cpp; the code itself says Problem V) | patterns, loops |
| [x-convert-to-decimal-2.cpp](assiut-newcomers-sheet/sheet-2-loops/x-convert-to-decimal-2.cpp) | [Convert To Decimal 2 (Sheet 2 X), work in progress](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/X) | Assiut newcomers Sheet #2 (loops) | binary, bits |
| [x-convert-to-decimal-2-v2.cpp](assiut-newcomers-sheet/sheet-2-loops/x-convert-to-decimal-2-v2.cpp) | [Convert To Decimal 2 (Sheet 2 X), unfinished draft](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/X) | Assiut newcomers Sheet #2 (was URI-beginner-sheet/S_2_X.cpp) | binary |
| [z-three-numbers.cpp](assiut-newcomers-sheet/sheet-2-loops/z-three-numbers.cpp) | [Three Numbers (Sheet 2 Z)](https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/Z) | Assiut newcomers Sheet #2 (loops) | brute force, math |

### `assiut-newcomers-sheet/sheet-3-arrays/` (17)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-summation.cpp](assiut-newcomers-sheet/sheet-3-arrays/a-summation.cpp) | [Summation (Sheet 3 A)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/A) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [b-searching.cpp](assiut-newcomers-sheet/sheet-3-arrays/b-searching.cpp) | [Searching (Sheet 3 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/B) | Assiut newcomers Sheet #3 (arrays) | arrays, searching |
| [c-replacement.cpp](assiut-newcomers-sheet/sheet-3-arrays/c-replacement.cpp) | [Replacement (Sheet 3 C)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/C) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [d-positions-in-array.cpp](assiut-newcomers-sheet/sheet-3-arrays/d-positions-in-array.cpp) | [Positions in array (Sheet 3 D)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/D) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [e-lowest-number.cpp](assiut-newcomers-sheet/sheet-3-arrays/e-lowest-number.cpp) | [Lowest Number (Sheet 3 E)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/E) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [f-reversing.cpp](assiut-newcomers-sheet/sheet-3-arrays/f-reversing.cpp) | [Reversing (Sheet 3 F)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/F) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [g-palindrome-array.cpp](assiut-newcomers-sheet/sheet-3-arrays/g-palindrome-array.cpp) | [Palindrome Array (Sheet 3 G)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/G) | Assiut newcomers Sheet #3 (arrays) | arrays, palindrome |
| [h-sorting.cpp](assiut-newcomers-sheet/sheet-3-arrays/h-sorting.cpp) | [Sorting (Sheet 3 H)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/H) | Assiut newcomers Sheet #3 (arrays) | sorting |
| [j-lucky-array.cpp](assiut-newcomers-sheet/sheet-3-arrays/j-lucky-array.cpp) | [Lucky Array (Sheet 3 J)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/J) | Assiut newcomers Sheet #3 (arrays) | arrays |
| [k-sum-digits.cpp](assiut-newcomers-sheet/sheet-3-arrays/k-sum-digits.cpp) | [Sum Digits (Sheet 3 K)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/K) | Assiut newcomers Sheet #3 (arrays) | strings, digits |
| [k-sum-digits-v2.cpp](assiut-newcomers-sheet/sheet-3-arrays/k-sum-digits-v2.cpp) | [Sum Digits (Sheet 3 K), second version](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/K) | Assiut newcomers Sheet #3 (was newcomer-sheet-3/K3.cpp) | strings, digits |
| [n-check-code.cpp](assiut-newcomers-sheet/sheet-3-arrays/n-check-code.cpp) | [Check Code (Sheet 3 N; same task as AtCoder ABC084 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/N) | Assiut newcomers Sheet #3 (arrays) | strings |
| [o-fibonacci.cpp](assiut-newcomers-sheet/sheet-3-arrays/o-fibonacci.cpp) | [Fibonacci (Sheet 3 O)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/O) | Assiut newcomers Sheet #3 (arrays) | dp, math |
| [o-fibonacci-v2.cpp](assiut-newcomers-sheet/sheet-3-arrays/o-fibonacci-v2.cpp) | [Fibonacci (Sheet 3 O), recursive version](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/O) | Assiut newcomers Sheet #3 (was newcomer-sheet-3/O-2.cpp) | recursion |
| [p-minimize-number.cpp](assiut-newcomers-sheet/sheet-3-arrays/p-minimize-number.cpp) | [Minimize Number (Sheet 3 P; same task as AtCoder ABC081 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/P) | Assiut newcomers Sheet #3 (arrays) | math |
| [q-count-subarrays.cpp](assiut-newcomers-sheet/sheet-3-arrays/q-count-subarrays.cpp) | [Count Subarrays (Sheet 3 Q)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/Q) | Assiut newcomers Sheet #3 (arrays) | arrays, brute force |
| [v-frequency-array.cpp](assiut-newcomers-sheet/sheet-3-arrays/v-frequency-array.cpp) | [Frequency Array (Sheet 3 V)](https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/V) | Assiut newcomers Sheet #3 (arrays) | frequency array |

### `assiut-newcomers-sheet/sheet-4-strings/` (12)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-create-a-new-string.cpp](assiut-newcomers-sheet/sheet-4-strings/a-create-a-new-string.cpp) | [Create A New String (Sheet 4 A)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/A) | Assiut newcomers Sheet #4 (strings) | strings |
| [b-lets-use-getline.cpp](assiut-newcomers-sheet/sheet-4-strings/b-lets-use-getline.cpp) | [Let's use Getline (Sheet 4 B)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/B) | Assiut newcomers Sheet #4 (strings) | strings, getline |
| [c-compare.cpp](assiut-newcomers-sheet/sheet-4-strings/c-compare.cpp) | [Compare (Sheet 4 C)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/C) | Assiut newcomers Sheet #4 (strings) | strings |
| [d-strings.cpp](assiut-newcomers-sheet/sheet-4-strings/d-strings.cpp) | [Strings (Sheet 4 D)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/D) | Assiut newcomers Sheet #4 (strings) | strings |
| [e-count.cpp](assiut-newcomers-sheet/sheet-4-strings/e-count.cpp) | [Count (Sheet 4 E)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/E) | Assiut newcomers Sheet #4 (strings) | strings, digits |
| [f-way-too-long-words.cpp](assiut-newcomers-sheet/sheet-4-strings/f-way-too-long-words.cpp) | [Way Too Long Words (Sheet 4 F; same task as CF 71A)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/F) | Assiut newcomers Sheet #4 (strings) | strings |
| [g-conversion.cpp](assiut-newcomers-sheet/sheet-4-strings/g-conversion.cpp) | [Conversion (Sheet 4 G)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/G) | Assiut newcomers Sheet #4 (strings) | strings, ascii |
| [h-good-or-bad.cpp](assiut-newcomers-sheet/sheet-4-strings/h-good-or-bad.cpp) | [Good or Bad (Sheet 4 H)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/H) | Assiut newcomers Sheet #4 (strings) | strings |
| [n-max-subsequence.cpp](assiut-newcomers-sheet/sheet-4-strings/n-max-subsequence.cpp) | [Max Subsequence (Sheet 4 N)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/N) | Assiut newcomers Sheet #4 (strings) | strings, greedy |
| [o-sort-string.cpp](assiut-newcomers-sheet/sheet-4-strings/o-sort-string.cpp) | [Sort String (Sheet 4 O)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/O) | Assiut newcomers Sheet #4 (strings) | sorting, strings |
| [o-sort-string-v2.cpp](assiut-newcomers-sheet/sheet-4-strings/o-sort-string-v2.cpp) | [Sort String (Sheet 4 O), counting-sort version](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/O) | Assiut newcomers Sheet #4 (was URI-beginner-sheet/S_4_K.cpp; the commented code at the bottom is an unfinished try at K "I Love strings") | counting sort, frequency array |
| [p-count-words.cpp](assiut-newcomers-sheet/sheet-4-strings/p-count-words.cpp) | [Count Words (Sheet 4 P)](https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/P) | Assiut newcomers Sheet #4 (strings) | strings |

### `assiut-newcomers-sheet/sheet-5-functions/` (8)

| File | Problem | Source | Tags |
|---|---|---|---|
| [b-print.cpp](assiut-newcomers-sheet/sheet-5-functions/b-print.cpp) | [Print (Sheet 5 B)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/B) | Assiut newcomers Sheet #5 (functions) | functions |
| [d-prime-function.cpp](assiut-newcomers-sheet/sheet-5-functions/d-prime-function.cpp) | [Prime Function (Sheet 5 D)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/D) | Assiut newcomers Sheet #5 (functions) | functions, primes |
| [e-swap.cpp](assiut-newcomers-sheet/sheet-5-functions/e-swap.cpp) | [Swap (Sheet 5 E)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/E) | Assiut newcomers Sheet #5 (functions) | functions, references |
| [f-equation.cpp](assiut-newcomers-sheet/sheet-5-functions/f-equation.cpp) | [Equation (Sheet 5 F)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/F) | Assiut newcomers Sheet #5 (functions) | functions, math |
| [g-max-and-min.cpp](assiut-newcomers-sheet/sheet-5-functions/g-max-and-min.cpp) | [Max and MIN (Sheet 5 G)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/G) | Assiut newcomers Sheet #5 (functions) | functions, arrays |
| [j-average.cpp](assiut-newcomers-sheet/sheet-5-functions/j-average.cpp) | [Average (Sheet 5 J)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/J) | Assiut newcomers Sheet #5 (functions) | functions |
| [l-new-array.cpp](assiut-newcomers-sheet/sheet-5-functions/l-new-array.cpp) | [New Array (Sheet 5 L)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/L) | Assiut newcomers Sheet #5 (functions) | functions, arrays |
| [m-distinct-numbers.cpp](assiut-newcomers-sheet/sheet-5-functions/m-distinct-numbers.cpp) | [Distinct Numbers (Sheet 5 M)](https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/M) | Assiut newcomers Sheet #5 (functions) | sorting |

### `bootcamp-contests/beginner-contest-1/` (3)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a.cpp](bootcamp-contests/beginner-contest-1/a.cpp) | Bootcamp beginner contest 1, problem A (original problem not identified) | Bootcamp beginner contest 1 (was B_C_B_A.cpp) | math |
| [b-abc163b-homework.cpp](bootcamp-contests/beginner-contest-1/b-abc163b-homework.cpp) | [Homework (AtCoder ABC163 B)](https://atcoder.jp/contests/abc163/tasks/abc163_b) | Bootcamp beginner contest 1, problem B | math |
| [c-cf1397a-juggling-letters.cpp](bootcamp-contests/beginner-contest-1/c-cf1397a-juggling-letters.cpp) | [Juggling Letters (CF 1397A)](https://codeforces.com/problemset/problem/1397/A) | Bootcamp beginner contest 1, problem C | strings, counting |

### `bootcamp-contests/contest-2-div2a-classics/` (16)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-cf677a-vanya-and-fence.cpp](bootcamp-contests/contest-2-div2a-classics/a-cf677a-vanya-and-fence.cpp) | [Vanya and Fence (CF 677A)](https://codeforces.com/problemset/problem/677/A) | Bootcamp contest 2 (B_C2), problem A | implementation |
| [b-cf734a-anton-and-danik.cpp](bootcamp-contests/contest-2-div2a-classics/b-cf734a-anton-and-danik.cpp) | [Anton and Danik (CF 734A)](https://codeforces.com/problemset/problem/734/A) | Bootcamp contest 2 (B_C2), problem B | implementation |
| [c-cf791a-bear-and-big-brother.cpp](bootcamp-contests/contest-2-div2a-classics/c-cf791a-bear-and-big-brother.cpp) | [Bear and Big Brother (CF 791A)](https://codeforces.com/problemset/problem/791/A) | Bootcamp contest 2 (B_C2), problem C | simulation |
| [d-cf231a-team.cpp](bootcamp-contests/contest-2-div2a-classics/d-cf231a-team.cpp) | [Team (CF 231A)](https://codeforces.com/problemset/problem/231/A) | Bootcamp contest 2 (B_C2), problem D | brute force |
| [e-cf263a-beautiful-matrix.cpp](bootcamp-contests/contest-2-div2a-classics/e-cf263a-beautiful-matrix.cpp) | [Beautiful Matrix (CF 263A)](https://codeforces.com/problemset/problem/263/A) | Bootcamp contest 2 (B_C2), problem E | implementation |
| [f-cf405a-gravity-flip.cpp](bootcamp-contests/contest-2-div2a-classics/f-cf405a-gravity-flip.cpp) | [Gravity Flip (CF 405A)](https://codeforces.com/problemset/problem/405/A) | Bootcamp contest 2 (B_C2), problem F | sorting |
| [g-cf112a-petya-and-strings.cpp](bootcamp-contests/contest-2-div2a-classics/g-cf112a-petya-and-strings.cpp) | [Petya and Strings (CF 112A)](https://codeforces.com/problemset/problem/112/A) | Bootcamp contest 2 (B_C2), problem G | strings |
| [h-cf236a-boy-or-girl.cpp](bootcamp-contests/contest-2-div2a-classics/h-cf236a-boy-or-girl.cpp) | [Boy or Girl (CF 236A)](https://codeforces.com/problemset/problem/236/A) | Bootcamp contest 2 (B_C2), problem H | strings |
| [i-cf59a-word.cpp](bootcamp-contests/contest-2-div2a-classics/i-cf59a-word.cpp) | [Word (CF 59A)](https://codeforces.com/problemset/problem/59/A) | Bootcamp contest 2 (B_C2), problem I | strings |
| [j-cf344a-magnets.cpp](bootcamp-contests/contest-2-div2a-classics/j-cf344a-magnets.cpp) | [Magnets (CF 344A)](https://codeforces.com/problemset/problem/344/A) | Bootcamp contest 2 (B_C2), problem J | implementation |
| [k-cf381a-sereja-and-dima.cpp](bootcamp-contests/contest-2-div2a-classics/k-cf381a-sereja-and-dima.cpp) | [Sereja and Dima (CF 381A)](https://codeforces.com/problemset/problem/381/A) | Bootcamp contest 2 (B_C2), problem K | greedy, two pointers |
| [l-cf266a-stones-on-the-table.cpp](bootcamp-contests/contest-2-div2a-classics/l-cf266a-stones-on-the-table.cpp) | [Stones on the Table (CF 266A)](https://codeforces.com/problemset/problem/266/A) | Bootcamp contest 2 (B_C2), problem L | implementation |
| [m-cf427a-police-recruits.cpp](bootcamp-contests/contest-2-div2a-classics/m-cf427a-police-recruits.cpp) | [Police Recruits (CF 427A)](https://codeforces.com/problemset/problem/427/A) | Bootcamp contest 2 (B_C2), problem M | implementation |
| [n-cf431a-black-square.cpp](bootcamp-contests/contest-2-div2a-classics/n-cf431a-black-square.cpp) | [Black Square (CF 431A)](https://codeforces.com/problemset/problem/431/A) | Bootcamp contest 2 (B_C2), problem N | implementation |
| [o-cf731a-night-at-the-museum.cpp](bootcamp-contests/contest-2-div2a-classics/o-cf731a-night-at-the-museum.cpp) | [Night at the Museum (CF 731A)](https://codeforces.com/problemset/problem/731/A) | Bootcamp contest 2 (B_C2), problem O | strings, greedy |
| [p-cf268a-games.cpp](bootcamp-contests/contest-2-div2a-classics/p-cf268a-games.cpp) | [Games (CF 268A)](https://codeforces.com/problemset/problem/268/A) | Bootcamp contest 2 (B_C2), problem P | brute force |

### `bootcamp-contests/contest-2/` (9)

| File | Problem | Source | Tags |
|---|---|---|---|
| [b-hr-camelcase.cpp](bootcamp-contests/contest-2/b-hr-camelcase.cpp) | [CamelCase (HackerRank)](https://www.hackerrank.com/challenges/camelcase/problem) | Bootcamp contest 2 (C_2), problem B | strings |
| [c-hr-strong-password.cpp](bootcamp-contests/contest-2/c-hr-strong-password.cpp) | [Strong Password (HackerRank)](https://www.hackerrank.com/challenges/strong-password/problem) | Bootcamp contest 2 (C_2), problem C | strings |
| [d.cpp](bootcamp-contests/contest-2/d.cpp) | Bootcamp contest 2, problem D (original problem not identified) | Bootcamp contest 2 (C_2), problem D | strings |
| [e-abc129b-balance.cpp](bootcamp-contests/contest-2/e-abc129b-balance.cpp) | [Balance (AtCoder ABC129 B)](https://atcoder.jp/contests/abc129/tasks/abc129_b) | Bootcamp contest 2 (C_2), problem E | prefix sums |
| [f-abc130b-bounding.cpp](bootcamp-contests/contest-2/f-abc130b-bounding.cpp) | [Bounding (AtCoder ABC130 B)](https://atcoder.jp/contests/abc130/tasks/abc130_b) | Bootcamp contest 2 (C_2), problem F | prefix sums |
| [g-cf1092b-teams-forming.cpp](bootcamp-contests/contest-2/g-cf1092b-teams-forming.cpp) | [Teams Forming (CF 1092B)](https://codeforces.com/problemset/problem/1092/B) | Bootcamp contest 2 (C_2), problem G | sorting, greedy |
| [i-cf1130a-be-positive.cpp](bootcamp-contests/contest-2/i-cf1130a-be-positive.cpp) | [Be Positive (CF 1130A)](https://codeforces.com/problemset/problem/1130/A) | Bootcamp contest 2 (C_2), problem I | implementation |
| [j-hr-hackerrank-in-a-string.cpp](bootcamp-contests/contest-2/j-hr-hackerrank-in-a-string.cpp) | [HackerRank in a String! (HackerRank)](https://www.hackerrank.com/challenges/hackerrank-in-a-string/problem) | Bootcamp contest 2 (C_2), problem J | strings, greedy |
| [m-hr-caesar-cipher.cpp](bootcamp-contests/contest-2/m-hr-caesar-cipher.cpp) | [Caesar Cipher (HackerRank)](https://www.hackerrank.com/challenges/caesar-cipher-1/problem) | Bootcamp contest 2 (C_2), problem M | strings |

### `bootcamp-contests/contest-3/` (6)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-abc097a-colorful-transceivers.cpp](bootcamp-contests/contest-3/a-abc097a-colorful-transceivers.cpp) | [Colorful Transceivers (AtCoder ABC097 A)](https://atcoder.jp/contests/abc097/tasks/abc097_a) | Bootcamp contest 3, problem A | implementation |
| [b-cf149a-business-trip.cpp](bootcamp-contests/contest-3/b-cf149a-business-trip.cpp) | [Business trip (CF 149A)](https://codeforces.com/problemset/problem/149/A) | Bootcamp contest 3, problem B | greedy, sorting |
| [c.cpp](bootcamp-contests/contest-3/c.cpp) | Bootcamp contest 3, problem C (original problem not identified) | Bootcamp contest 3, problem C | number theory, gcd |
| [d-uva272-tex-quotes.cpp](bootcamp-contests/contest-3/d-uva272-tex-quotes.cpp) | [TEX Quotes (UVa 272)](https://onlinejudge.org/external/2/272.pdf) | Bootcamp contest 3, problem D | strings, io |
| [e.cpp](bootcamp-contests/contest-3/e.cpp) | Bootcamp contest 3, problem E (original problem not identified) | Bootcamp contest 3, problem E | binary search |
| [f-cf474b-worms.cpp](bootcamp-contests/contest-3/f-cf474b-worms.cpp) | [Worms (CF 474B)](https://codeforces.com/problemset/problem/474/B) | Bootcamp contest 3, problem F | precomputation, prefix sums |

### `bootcamp-contests/contest-4/` (2)

| File | Problem | Source | Tags |
|---|---|---|---|
| [a-cf750a-new-year-and-hurry.cpp](bootcamp-contests/contest-4/a-cf750a-new-year-and-hurry.cpp) | [New Year and Hurry (CF 750A)](https://codeforces.com/problemset/problem/750/A) | Bootcamp contest 4, problem A | brute force |
| [b-cf148a-insomnia-cure.cpp](bootcamp-contests/contest-4/b-cf148a-insomnia-cure.cpp) | [Insomnia cure (CF 148A)](https://codeforces.com/problemset/problem/148/A) | Bootcamp contest 4, problem B | brute force, math |

### `bootcamp-contests/` (1)

| File | Problem | Source | Tags |
|---|---|---|---|
| [r-bc-a.cpp](bootcamp-contests/r-bc-a.cpp) | Bootcamp contest R_BC, problem A (original problem not identified) | Bootcamp contest (R_BC), problem A | math |

### `classic-algorithms/` (5)

| File | Problem | Source | Tags |
|---|---|---|---|
| [bubble-sort.c](classic-algorithms/bubble-sort.c) | Bubble sort (C) | Algorithm practice (was ds-algorithm/BubbleSortAlgorithm.c) | sorting |
| [towers-of-hanoi.c](classic-algorithms/towers-of-hanoi.c) | Towers of Hanoi (C) | Algorithm practice (was ds-algorithm/TowersOfHanoi.c) | recursion |
| [dijkstra-adjacency-matrix.cpp](classic-algorithms/dijkstra-adjacency-matrix.cpp) | Dijkstra on an adjacency matrix | Algorithm practice (was URI-beginner-sheet/cont.cpp) | graphs, shortest path |
| [binary-search-tree-traversals.cpp](classic-algorithms/binary-search-tree-traversals.cpp) | Binary search tree: insert and traversals | Data-structures lab (was URI-beginner-sheet/labDS.cpp) | bst, trees, recursion |
| [primes-up-to-n.cpp](classic-algorithms/primes-up-to-n.cpp) | Primes up to n (trial division) | Algorithm practice (was URI-beginner-sheet/prime.cpp) | primes, number theory |

### `misc/` (7)

| File | Problem | Source | Tags |
|---|---|---|---|
| [calculator-console-app.cpp](misc/calculator-console-app.cpp) | Console calculator project | Small menu-driven project (was newcomer-sheet-1/Calculator.cpp) | project, functions |
| [cp-template.cpp](misc/cp-template.cpp) | Contest template | Personal template (was URI-beginner-sheet/template.cpp) | template |
| [echo-string.cpp](misc/echo-string.cpp) | Echo a string | Practice (was URI-beginner-sheet/try.cpp) | io |
| [find-arithmetic-operator.cpp](misc/find-arithmetic-operator.cpp) | Find the arithmetic operator | Practice (was URI-beginner-sheet/try_hard.cpp) | conditions |
| [float-or-int-check.cpp](misc/float-or-int-check.cpp) | Float or int check | Practice (was URI-beginner-sheet/float_int.cpp) | io |
| [count-multiples-of-six.cpp](misc/count-multiples-of-six.cpp) | Count multiples of 6 (source not identified) | Unknown (was URI-beginner-sheet/A.cpp) | math |
| [unfinished-draft.cpp](misc/unfinished-draft.cpp) | Unfinished draft (source not identified) | Unknown (was URI-beginner-sheet/I.cpp) | draft |
