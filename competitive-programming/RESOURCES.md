# Resources

This page replaces two old notes files, `CF-Newcommer-Sheet-Links.txt` and `contestSites.txt`.
It keeps every link and the bootcamp class outlines from them.

## Training sheets

- **Assiut University newcomers sheets (Codeforces group):** https://codeforces.com/group/MWSDmqGsZm/contests
  You must join the group to open these contests. The solutions are in
  [`assiut-newcomers-sheet/`](assiut-newcomers-sheet/).
  | Sheet | Topic | Contest id |
  |---|---|---|
  | 1 | Data types, conditions | 219158 |
  | 2 | Loops | 219432 |
  | 3 | Arrays | 219774 |
  | 4 | Strings | 219856 |
  | 5 | Functions | 223205 |
- **Junior training sheet (Google Sheet):** https://docs.google.com/spreadsheets/d/1iJZWP2nS_OB3kCTjq8L6TrJJ4o-5lhxDOyTaocSYc-k/edit
- **Second training sheet (Google Sheet; it had no title in the old notes):** https://docs.google.com/spreadsheets/d/1S-GbdzB2A5FaFUWmUAQ5DUlW7wjYjev55_w9SvXZMEg/edit?usp=sharing

## Online judges

| Judge | Link | Notes |
|---|---|---|
| Codeforces | https://codeforces.com | Weekly rated rounds, huge problemset, EDU section |
| AtCoder | https://atcoder.jp | ABC every weekend; very clean statements and tests |
| Toph | https://toph.co | Bangladeshi judge, local contests |
| CodeChef | https://www.codechef.com | Starters contests every week |
| vJudge | https://vjudge.net | Virtual contests that mix problems from many judges |
| StopStalk | https://www.stopstalk.com | Tracks your submissions across judges |

## Libraries

- Big integer with operator overloading (C++): https://github.com/NaimHasanPappu/Algorithm/blob/master/BigInteger.cpp

## Bootcamp class outlines

### Class 1: getting started

1. What competitive programming is, and why to do it.
2. How to start:
   - knowing the question sets;
   - compiling and judging;
   - how online judges work;
   - online judges: Codeforces, AtCoder, vJudge;
   - programming contests (ICPC, Codeforces, CodeChef, ...).
3. Introduction to the Codeforces newcomer sheet.
4. Solving the first problem.
5. Data types and when each one is used.
6. When data overflow happens.
7. Time complexity, and why it matters.
8. The different input and output formats.
9. Instructions for the upcoming classes.

### Class 2: loops

1. Loops: the three loop types, `break`, `continue`.
2. Nested loops.
3. Time complexity.
4. Problems to solve with loops:
   - Problem G;
   - more on data overflow;
   - palindrome;
   - prime check in O(n) and O(sqrt n);
   - GCD and LCM;
   - sum of the digits of a number;
   - Fibonacci;
   - pattern printing.
5. Input and output with test cases.
6. UVa 256.
7. Problems from Sheet 1.

### Class 6: strings

- C strings and C++ `std::string`: input and output, `size()` and `length()`.
- `getline` and `cin.ignore()`.
- The built-in comparison operators, and concatenation.
- ASCII values:
  - lower case, upper case, and digit conversion;
  - a character count array.
- Substrings, subsequences, palindromes.
- Built-in functions: `sort()`, `reverse()`, `swap()`, `substr()`.
- Problems: E, G, J, L, O (from the class PDF).

### Class 7: big numbers

- The big integer library linked above.

### Class 9: basic number theory

- GCD with a loop from 1 to N, then in O(log N) with Euclid and the built-in `__gcd` / `std::gcd`.
- LCM.
- Sheet 6 H.
- Prime checks: up to N, up to N/2, up to sqrt N.
- Sheet 6 B.
- Modular arithmetic: +, -, *, /.
- Sheet 6 Q and M.
