# 05 — Your first ~100 problems

A ladder of beginner problems, **easiest first**. Every link goes straight to the problem.
(Codeforces IDs and difficulty ratings were checked against the Codeforces problem list; the CSES IDs against the CSES problem set.)

**How to use this list**

* Go **in order** inside each stage. Stages 1–3 can be done before stage 4–6, or mixed — your choice.
* Give each problem an honest **20–40 minutes** before reading the hint column. Hints are deliberately short.
* Still stuck? Read the editorial / other people's accepted code, then **close it and write your own** (see
  [03-how-online-judges-work.md](03-how-online-judges-work.md#7-how-to-read-an-editorial)).
* Tick the box in your own copy (or in [`roadmap/progress-tracker.md`](../roadmap/progress-tracker.md)).
* Read the **constraints** every time. Half of the "easy" Wrong Answers here are `int` overflow.

| Stage | Problems | Skills |
|---|---|---|
| [1. Input, math and if/else](#stage-1--input-math-and-ifelse) | 1–20 | reading numbers, formulas, conditions, `long long` |
| [2. Strings](#stage-2--strings) | 21–40 | `string`, characters, counting letters |
| [3. Arrays, counting and simulation](#stage-3--arrays-counting-and-simulation) | 41–68 | loops over arrays, sorting, greedy, `set`/`map` |
| [4. AtCoder Beginners Selection](#stage-4--atcoder-beginners-selection) | 69–79 | the same skills, cleaner statements, brute force |
| [5. CSES Introductory Problems](#stage-5--cses-introductory-problems) | 80–98 | math, recursion, backtracking, bit tricks |
| [6. LeetCode Easy (interview style)](#stage-6--leetcode-easy-interview-style) | 99–109 | write a function, hashing, two pointers, stack |

"CF 800" = Codeforces difficulty rating 800, the easiest level.

---

## Stage 1 — Input, math and if/else

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 1 | [4A Watermelon](https://codeforces.com/problemset/problem/4/A) | CF 800 | math, if | Worked out in [page 04](04-problem-solving-method.md). Watch out for `w = 2`. |
| 2 | [50A Domino piling](https://codeforces.com/problemset/problem/50/A) | CF 800 | math | Each domino covers 2 squares. |
| 3 | [231A Team](https://codeforces.com/problemset/problem/231/A) | CF 800 | loops | Count lines whose three numbers sum to at least 2. |
| 4 | [282A Bit++](https://codeforces.com/problemset/problem/282/A) | CF 800 | strings, if | Only check whether the statement contains a `+`. |
| 5 | [158A Next Round](https://codeforces.com/problemset/problem/158/A) | CF 800 | arrays | Compare with the k-th score, **and** the score must be positive. |
| 6 | [617A Elephant](https://codeforces.com/problemset/problem/617/A) | CF 800 | math | Always take the biggest step (5) — ceil(x / 5). |
| 7 | [546A Soldier and Bananas](https://codeforces.com/problemset/problem/546/A) | CF 800 | math | Total cost is k·(1 + 2 + … + w). He may need to borrow 0. |
| 8 | [791A Bear and Big Brother](https://codeforces.com/problemset/problem/791/A) | CF 800 | simulation | Simulate year by year until Limak is heavier. |
| 9 | [977A Wrong Subtraction](https://codeforces.com/problemset/problem/977/A) | CF 800 | simulation | Do exactly what the statement says, k times. |
| 10 | [1030A In Search of an Easy Problem](https://codeforces.com/problemset/problem/1030/A) | CF 800 | loops | One "1" is enough to make it hard. |
| 11 | [785A Anton and Polyhedrons](https://codeforces.com/problemset/problem/785/A) | CF 800 | strings, if | Map each shape name to its face count (4, 6, 8, 12, 20). |
| 12 | [486A Calculating Function](https://codeforces.com/problemset/problem/486/A) | CF 800 | math, `long long` | Pair up the terms: (−1 + 2) + (−3 + 4) + … `n` is up to 10¹⁵. |
| 13 | [318A Even Odds](https://codeforces.com/problemset/problem/318/A) | CF 900 | math, `long long` | First come (n+1)/2 odd numbers. Don't build the array. |
| 14 | [479A Expression](https://codeforces.com/problemset/problem/479/A) | CF 1000 | brute force | There are only a few ways to place `+`, `*` and brackets. Try them all. |
| 15 | [705A Hulk](https://codeforces.com/problemset/problem/705/A) | CF 800 | strings, loops | Alternate "I hate" / "I love", join with " that ", end with " it". |
| 16 | [677A Vanya and Fence](https://codeforces.com/problemset/problem/677/A) | CF 800 | loops | Tall friends take width 2, others width 1. |
| 17 | [750A New Year and Hurry](https://codeforces.com/problemset/problem/750/A) | CF 800 | simulation | 240 minutes in total; problem i takes 5·i minutes; keep k minutes for travel. |
| 18 | [1328A Divisibility Problem](https://codeforces.com/problemset/problem/1328/A) | CF 800 | math, `%` | The answer is (b − a % b) % b. Why the last `% b`? |
| 19 | [996A Hit the Lottery](https://codeforces.com/problemset/problem/996/A) | CF 800 | greedy | Use as many of the biggest bill as possible, then the next. |
| 20 | [1A Theatre Square](https://codeforces.com/problemset/problem/1/A) | CF 1000 | math, `long long` | Worked out in [page 04](04-problem-solving-method.md). ceil × ceil. |

## Stage 2 — Strings

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 21 | [71A Way Too Long Words](https://codeforces.com/problemset/problem/71/A) | CF 800 | strings | Length > 10 → first letter + (length − 2) + last letter. |
| 22 | [112A Petya and Strings](https://codeforces.com/problemset/problem/112/A) | CF 800 | strings | Make both lowercase, then compare with `<`. |
| 23 | [281A Word Capitalization](https://codeforces.com/problemset/problem/281/A) | CF 800 | strings | Change only the first character. |
| 24 | [236A Boy or Girl](https://codeforces.com/problemset/problem/236/A) | CF 800 | counting | Count **distinct** letters (a `set<char>` or a bool[26]). |
| 25 | [59A Word](https://codeforces.com/problemset/problem/59/A) | CF 800 | strings | Count uppercase vs lowercase letters. Ties go to lowercase. |
| 26 | [131A cAPS lOCK](https://codeforces.com/problemset/problem/131/A) | CF 1000 | strings | Check: is every letter after the first uppercase? Then flip all cases. |
| 27 | [118A String Task](https://codeforces.com/problemset/problem/118/A) | CF 1000 | strings | Lowercase, drop vowels (`y` counts as a vowel here!), put `.` before the rest. |
| 28 | [339A Helpful Maths](https://codeforces.com/problemset/problem/339/A) | CF 800 | sorting | Take the digits out, sort them, put the `+` back. |
| 29 | [41A Translation](https://codeforces.com/problemset/problem/41/A) | CF 800 | strings | Reverse one string and compare. |
| 30 | [110A Nearly Lucky Number](https://codeforces.com/problemset/problem/110/A) | CF 800 | strings | Read the number as a string. Count 4s and 7s; is that count 4 or 7? |
| 31 | [520A Pangram](https://codeforces.com/problemset/problem/520/A) | CF 800 | counting | Mark each letter seen (ignore case). Are all 26 marked? |
| 32 | [266A Stones on the Table](https://codeforces.com/problemset/problem/266/A) | CF 800 | strings | Count neighbours with the same colour. |
| 33 | [734A Anton and Danik](https://codeforces.com/problemset/problem/734/A) | CF 800 | counting | Count `A`s and `D`s. |
| 34 | [1367A Short Substrings](https://codeforces.com/problemset/problem/1367/A) | CF 800 | strings | Take b[0], then every second character starting from index 1. Multiple test cases! |
| 35 | [61A Ultra-Fast Mathematician](https://codeforces.com/problemset/problem/61/A) | CF 800 | strings | Different digits → `1`, same → `0`. Keep leading zeros. |
| 36 | [133A HQ9+](https://codeforces.com/problemset/problem/133/A) | CF 900 | strings | Only `H`, `Q` and `9` print something. `+` prints nothing. |
| 37 | [58A Chat room](https://codeforces.com/problemset/problem/58/A) | CF 1000 | greedy | Look for `h`, then `e` after it, then `l`, `l`, `o` — a subsequence. |
| 38 | [141A Amusing Joke](https://codeforces.com/problemset/problem/141/A) | CF 800 | sorting | Join the two names, sort, compare with the sorted pile. |
| 39 | [32B Borze](https://codeforces.com/problemset/problem/32/B) | CF 800 | parsing | Read left to right: `.` → 0, `-.` → 1, `--` → 2. |
| 40 | [96A Football](https://codeforces.com/problemset/problem/96/A) | CF 900 | strings | Is `"0000000"` or `"1111111"` inside the string? (`find`) |

## Stage 3 — Arrays, counting and simulation

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 41 | [263A Beautiful Matrix](https://codeforces.com/problemset/problem/263/A) | CF 800 | 2D arrays | Answer = row distance + column distance to the centre. |
| 42 | [69A Young Physicist](https://codeforces.com/problemset/problem/69/A) | CF 1000 | arrays | Sum x, y and z separately. All three must be 0. |
| 43 | [116A Tram](https://codeforces.com/problemset/problem/116/A) | CF 800 | simulation | Track people inside after each stop; remember the maximum. |
| 44 | [344A Magnets](https://codeforces.com/problemset/problem/344/A) | CF 800 | arrays | A new group starts whenever a magnet differs from the previous one. |
| 45 | [467A George and Accommodation](https://codeforces.com/problemset/problem/467/A) | CF 800 | loops | Count rooms with at least 2 free places. |
| 46 | [228A Is your horseshoe on the other hoof?](https://codeforces.com/problemset/problem/228/A) | CF 800 | set | 4 − (number of distinct colours). |
| 47 | [443A Anton and Letters](https://codeforces.com/problemset/problem/443/A) | CF 800 | set | Count distinct letters. The set can be empty: `{}`. |
| 48 | [427A Police Recruits](https://codeforces.com/problemset/problem/427/A) | CF 800 | simulation | Keep a count of free officers. A crime with 0 free officers goes untreated. |
| 49 | [469A I Wanna Be the Guy](https://codeforces.com/problemset/problem/469/A) | CF 800 | set | Mark every level either player can pass. Are 1..n all marked? |
| 50 | [381A Sereja and Dima](https://codeforces.com/problemset/problem/381/A) | CF 800 | two pointers | Two indexes, one at each end; take the larger card each turn. |
| 51 | [136A Presents](https://codeforces.com/problemset/problem/136/A) | CF 800 | arrays | If friend i gave to p[i], then `ans[p[i]] = i`. |
| 52 | [702A Maximum Increase](https://codeforces.com/problemset/problem/702/A) | CF 800 | arrays | Longest run where each element is bigger than the one before. |
| 53 | [155A I_love_%username%](https://codeforces.com/problemset/problem/155/A) | CF 800 | arrays | Keep the best and worst so far; count new records (not the first contest). |
| 54 | [160A Twins](https://codeforces.com/problemset/problem/160/A) | CF 900 | greedy, sorting | Sort big to small; take coins until yours are **strictly** more than half. |
| 55 | [266B Queue at the School](https://codeforces.com/problemset/problem/266/B) | CF 800 | simulation | Each second, swap every `BG` → `GB` — but skip the next index after a swap. |
| 56 | [200B Drinks](https://codeforces.com/problemset/problem/200/B) | CF 800 | math | It's just the average. Print enough decimal places. |
| 57 | [148A Insomnia cure](https://codeforces.com/problemset/problem/148/A) | CF 800 | loops | For each dragon 1..d, is it divisible by k, l, m **or** n? |
| 58 | [271A Beautiful Year](https://codeforces.com/problemset/problem/271/A) | CF 800 | brute force | Try y+1, y+2, … until all four digits differ. |
| 59 | [122A Lucky Division](https://codeforces.com/problemset/problem/122/A) | CF 1000 | brute force | Few lucky numbers are ≤ 1000. Check divisibility by each. |
| 60 | [25A IQ test](https://codeforces.com/problemset/problem/25/A) | CF 1300 | counting | Count evens. The odd one out has the "rare" parity. Print a 1-based index. |
| 61 | [405A Gravity Flip](https://codeforces.com/problemset/problem/405/A) | CF 900 | sorting | Gravity to the right = sorted columns. |
| 62 | [1352A Sum of Round Numbers](https://codeforces.com/problemset/problem/1352/A) | CF 800 | math | Each non-zero digit times its place value is one round number. |
| 63 | [432A Choosing Teams](https://codeforces.com/problemset/problem/432/A) | CF 800 | counting | Count people with y + k ≤ 5; teams = count / 3. |
| 64 | [339B Xenia and Ringroad](https://codeforces.com/problemset/problem/339/B) | CF 1000 | simulation, `long long` | Moving only clockwise: forward if target ≥ current, else wrap around. The total can pass 2·10⁹. |
| 65 | [230A Dragons](https://codeforces.com/problemset/problem/230/A) | CF 1000 | greedy, sorting | Fight the weakest dragons first (sort by strength). |
| 66 | [509A Maximum in Table](https://codeforces.com/problemset/problem/509/A) | CF 800 | 2D arrays | Build the table: each cell = cell above + cell to the left. |
| 67 | [158B Taxi](https://codeforces.com/problemset/problem/158/B) | CF 1100 | greedy | Count groups of 1, 2, 3, 4. Pair 3s with 1s, 2s with 2s, then fill with the rest. |
| 68 | [4C Registration System](https://codeforces.com/problemset/problem/4/C) | CF 1300 | `map` | `map<string,int>` counts how many times each name was seen. |

## Stage 4 — AtCoder Beginners Selection

A short official set made for newcomers. Statements are clear and the samples are good.
AtCoder problems always read from standard input, like Codeforces.

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 69 | [Welcome to AtCoder](https://atcoder.jp/contests/abs/tasks/practice_1) | AtCoder | I/O | Read three numbers and a string; print the sum and the string. |
| 70 | [ABC086 A — Product](https://atcoder.jp/contests/abs/tasks/abc086_a) | AtCoder | math | Is a·b even? |
| 71 | [ABC081 A — Placing Marbles](https://atcoder.jp/contests/abs/tasks/abc081_a) | AtCoder | strings | Count the `1`s. |
| 72 | [ABC081 B — Shift only](https://atcoder.jp/contests/abs/tasks/abc081_b) | AtCoder | simulation | Halve all numbers while all are even; count rounds. |
| 73 | [ABC087 B — Coins](https://atcoder.jp/contests/abs/tasks/abc087_b) | AtCoder | brute force | Three nested loops over the coin counts are fast enough (≤ 51³). |
| 74 | [ABC083 B — Some Sums](https://atcoder.jp/contests/abs/tasks/abc083_b) | AtCoder | digit sum | For each i from 1 to N, compute its digit sum and check the range. |
| 75 | [ABC088 B — Card Game for Two](https://atcoder.jp/contests/abs/tasks/abc088_b) | AtCoder | greedy, sorting | Sort big to small; players take turns from the top. |
| 76 | [ABC085 B — Kagami Mochi](https://atcoder.jp/contests/abs/tasks/abc085_b) | AtCoder | set | Answer = number of distinct sizes. |
| 77 | [ABC085 C — Otoshidama](https://atcoder.jp/contests/abs/tasks/abc085_c) | AtCoder | brute force | Loop over two bill counts; the third is then fixed. O(N²) is fine. |
| 78 | [ABC049 C — Daydream](https://atcoder.jp/contests/abs/tasks/arc065_a) | AtCoder | greedy, strings | Match the words from the **end** of the string — then there's no ambiguity. |
| 79 | [ABC086 C — Traveling](https://atcoder.jp/contests/abs/tasks/arc089_a) | AtCoder | math | Each step: distance must be ≤ time, and have the same parity (odd/even) as time. |

## Stage 5 — CSES Introductory Problems

CSES needs a free login to submit. These are harder than stages 1–4 — numbers 93–98 can wait until you've done
recursion and backtracking (see [`dsa/11-backtracking`](../dsa/11-backtracking/)).

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 80 | [Weird Algorithm](https://cses.fi/problemset/task/1068) | CSES | simulation | Just simulate. Values can grow past 2·10⁹ — `long long`. |
| 81 | [Missing Number](https://cses.fi/problemset/task/1083) | CSES | math | Expected sum n(n+1)/2 minus the actual sum (`long long`). |
| 82 | [Repetitions](https://cses.fi/problemset/task/1069) | CSES | strings | Longest run of the same letter. |
| 83 | [Increasing Array](https://cses.fi/problemset/task/1094) | CSES | greedy | Worked out in [page 04](04-problem-solving-method.md). |
| 84 | [Permutations](https://cses.fi/problemset/task/1070) | CSES | constructive | Try n = 1..5 by hand. Evens first, then odds. n = 2 and 3 are impossible. |
| 85 | [Number Spiral](https://cses.fi/problemset/task/1071) | CSES | math | Find the "layer" max(y, x); its direction depends on whether it is even or odd. |
| 86 | [Two Knights](https://cses.fi/problemset/task/1072) | CSES | counting | All pairs minus attacking pairs. Attacking pairs live in 2×3 and 3×2 boxes. |
| 87 | [Two Sets](https://cses.fi/problemset/task/1092) | CSES | greedy | Possible only if 1+…+n is even. Then take numbers from n downwards greedily. |
| 88 | [Bit Strings](https://cses.fi/problemset/task/1617) | CSES | modulo | 2ⁿ mod (10⁹+7). Take `% MOD` after every multiplication. |
| 89 | [Trailing Zeros](https://cses.fi/problemset/task/1618) | CSES | math | Count factors of 5: n/5 + n/25 + n/125 + … |
| 90 | [Coin Piles](https://cses.fi/problemset/task/1754) | CSES | math | Each move removes 3 coins in total. One pile can't be more than double the other. |
| 91 | [Palindrome Reorder](https://cses.fi/problemset/task/1755) | CSES | counting | Count letters. At most one letter may have an odd count; it goes in the middle. |
| 92 | [Gray Code](https://cses.fi/problemset/task/2205) | CSES | bits | The i-th Gray code is `i ^ (i >> 1)`. |
| 93 | [Tower of Hanoi](https://cses.fi/problemset/task/2165) | CSES | recursion | Move n−1 disks away, move the biggest, move n−1 back. See [`code/04`](code/04-functions-and-recursion.cpp). |
| 94 | [Creating Strings](https://cses.fi/problemset/task/1622) | CSES | permutations | Sort, then loop with `next_permutation` (it skips duplicates for you). |
| 95 | [Apple Division](https://cses.fi/problemset/task/1623) | CSES | brute force | n ≤ 20 → try all 2ⁿ splits. See [`code/04`](code/04-functions-and-recursion.cpp). |
| 96 | [Chessboard and Queens](https://cses.fi/problemset/task/1624) | CSES | backtracking | Place one queen per row; track used columns and both diagonals. |
| 97 | [Digit Queries](https://cses.fi/problemset/task/2431) | CSES | math | Skip whole blocks: 9 one-digit numbers, 90 two-digit, 900 three-digit… |
| 98 | [Grid Path Description](https://cses.fi/problemset/task/1625) | CSES | backtracking | (Formerly called "Grid Paths".) **Hard** — needs clever pruning. Save it for later. |

## Stage 6 — LeetCode Easy (interview style)

On LeetCode you **don't** read input. You fill in a function inside `class Solution`, and LeetCode calls it.
This is the format of a Google coding interview. Practise saying the Big-O of every solution out loud.

| # | Problem | Platform | Topic | Hint |
|---|---|---|---|---|
| 99 | [412. Fizz Buzz](https://leetcode.com/problems/fizz-buzz/) | LeetCode | warm-up | Check divisibility by 15 first. |
| 100 | [1. Two Sum](https://leetcode.com/problems/two-sum/) | LeetCode | hashing | For each number, is `target - x` already in a hash map? O(n). |
| 101 | [217. Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | LeetCode | hashing | `unordered_set`; or sort and compare neighbours. |
| 102 | [242. Valid Anagram](https://leetcode.com/problems/valid-anagram/) | LeetCode | counting | Count 26 letters up for one string, down for the other. |
| 103 | [9. Palindrome Number](https://leetcode.com/problems/palindrome-number/) | LeetCode | math | Negative numbers are never palindromes. Reverse the digits in `long long`. |
| 104 | [125. Valid Palindrome](https://leetcode.com/problems/valid-palindrome/) | LeetCode | two pointers | Two indexes from both ends; skip non-alphanumeric characters. |
| 105 | [26. Remove Duplicates from Sorted Array](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | LeetCode | two pointers | One "read" index, one "write" index. |
| 106 | [283. Move Zeroes](https://leetcode.com/problems/move-zeroes/) | LeetCode | two pointers | Write the non-zeros forward in order, then fill the rest with 0. |
| 107 | [121. Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | LeetCode | arrays | Track the cheapest price so far; best profit = max(price − cheapest). |
| 108 | [136. Single Number](https://leetcode.com/problems/single-number/) | LeetCode | bits | `x ^ x = 0`, so XOR of everything leaves the single one. |
| 109 | [20. Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) | LeetCode | stack | Push openers; each closer must match the top of the stack. |

---

## After these

* You'll be ready for Phase 1 of the [roadmap](../roadmap/README.md) and the pattern folders in [`dsa/`](../dsa/).
* Start doing **live contests**: Codeforces Div. 4 / Div. 3, and AtCoder Beginner Contest (ABC) every Saturday.
* More beginner sheets live in [`competitive-programming/`](../competitive-programming/) (Assiut newcomers sheet,
  beecrowd/URI beginner problems).
