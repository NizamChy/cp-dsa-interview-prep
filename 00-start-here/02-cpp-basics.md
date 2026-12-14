# 02 — C++ crash course for problem solving

This page teaches only the C++ you need to start solving problems. It is not a full C++ course.
Each section has a tiny example and a **Common beginner mistake** box.

All examples are tested in runnable files in [`code/`](code/). Each file checks itself with `assert`
(a line that stops the program if something is false) and prints `OK` at the end. **Type them out and run them.**

| File | Sections |
|---|---|
| [`code/01-io-and-types.cpp`](code/01-io-and-types.cpp) | 1, 2 |
| [`code/02-loops-and-arrays.cpp`](code/02-loops-and-arrays.cpp) | 3, 4, 5 |
| [`code/03-strings.cpp`](code/03-strings.cpp) | 6 |
| [`code/04-functions-and-recursion.cpp`](code/04-functions-and-recursion.cpp) | 7, 9, 11 |
| [`code/05-vectors-and-sorting.cpp`](code/05-vectors-and-sorting.cpp) | 8, 10 |

> Why C++? It is fast, every judge supports it, and almost all CP tutorials use it. Google lets you interview in
> C++, Java, Python, Go and others — see the [FAQ](06-faq.md) for an honest comparison.

---

## 0. The skeleton of every solution

```cpp
#include <bits/stdc++.h>   // includes the whole standard library at once (works with g++)
using namespace std;        // lets you write cout instead of std::cout

int main() {
    // your code here
    return 0;               // 0 means "finished normally"
}
```

* `<bits/stdc++.h>` is a GCC shortcut. It's great for contests. In real company code you include only what you use
  (`<iostream>`, `<vector>`, …), and in an interview either is fine if you say so.
* Every statement ends with `;`. Code blocks go inside `{ }`.
* `//` starts a comment. The compiler ignores comments.

---

## 1. Input and output

```cpp
int a, b;
cin >> a >> b;                 // reads two numbers separated by spaces or newlines
cout << a + b << '\n';         // prints the sum and a newline

string name;
cin >> name;                   // reads ONE word (stops at a space)

string line;
getline(cin, line);            // reads a WHOLE line, spaces included

cout << fixed << setprecision(2) << 3.14159 << '\n';   // prints 3.14
```

Reading until the input ends (useful when the problem doesn't tell you how many numbers there are):
```cpp
int x;
while (cin >> x) { /* use x */ }
```

> **Common beginner mistake:** using `cin >> n;` and then `getline(cin, s);`. The `getline` reads the *rest of the
> first line*, which is empty, so `s == ""`. Fix: write `cin >> n >> ws;` (skip whitespace) or `cin.ignore();`
> before `getline`. The file [`01-io-and-types.cpp`](code/01-io-and-types.cpp) shows this bug and the fix.

> **Common beginner mistake #2:** printing extra text such as `"Enter a number:"`. The judge compares your output
> **exactly** with the correct one. Print only what the problem asks for.

---

## 2. Data types, ranges and overflow

| Type | Holds | Range (approx.) | Use it for |
|---|---|---|---|
| `int` | whole numbers | −2.1 × 10⁹ … 2.1 × 10⁹ (`INT_MAX = 2147483647`) | most counters and values up to ~10⁹ |
| `long long` | whole numbers | −9.2 × 10¹⁸ … 9.2 × 10¹⁸ | sums, products, anything that might pass 2 × 10⁹ |
| `double` | decimals | about 15–16 correct digits | geometry, averages |
| `char` | one character | `'a'`, `'Z'`, `'7'` (really a small number: `'a' == 97`) | letters |
| `bool` | `true` / `false` | — | yes/no flags |
| `string` | text | any length | words, lines |

**Overflow** means the answer is too big for its type. With `int`, the result becomes garbage (and in C++ it is
officially "undefined behaviour" — anything can happen).

```cpp
int a = 100000, b = 100000;
long long wrong = a * b;          // BUG: a * b is computed as int FIRST, overflows, THEN becomes long long
long long right = 1LL * a * b;    // OK: 1LL is a long long, so the whole product is long long
                                  // right == 10000000000
```

Rules of thumb:
* If the **answer** or any **sum/product** can go above ~2 × 10⁹, use `long long`.
* `n * (n + 1) / 2` with `n = 100000` is `5000050000` — already too big for `int`.
* Read the constraints: if values go up to 10⁹ and you add two of them, that is 2 × 10⁹ — dangerously close to the
  limit. Use `long long`.

**Integer division throws away the fraction:**
```cpp
7 / 2      // 3   (not 3.5)
7.0 / 2    // 3.5 (one double makes it a double division)
-7 / 2     // -3  (rounds toward zero)
7 % 3      // 1   (remainder)
-7 % 3     // -1  (the sign follows the left number!)
(a + b - 1) / b   // ceil(a / b) for positive a, b — no doubles needed
```

**Doubles are not exact:** `0.1 + 0.2` is `0.30000000000000004`, so `0.1 + 0.2 == 0.3` is **false**.
Compare doubles with a tolerance: `fabs(x - y) < 1e-9`. When you can, stay with integers.

**Characters are numbers:** `'a' == 97`, `'A' == 65`, `'0' == 48`. So `'7' - '0' == 7` turns a digit character into
its value, and `c - 'a'` turns `'a'..'z'` into `0..25`.

> **Common beginner mistake:** `long long x = a * b;` where `a` and `b` are `int`. The variable on the left
> doesn't matter — the multiplication already overflowed. Make the inputs `long long`, or write `1LL * a * b`.
> All of this is tested in [`01-io-and-types.cpp`](code/01-io-and-types.cpp).

---

## 3. if / else

```cpp
int marks = 75;
if (marks >= 80) cout << "A+";
else if (marks >= 70) cout << "A";      // this one runs
else cout << "below A";
```

Comparison operators: `==` (equal), `!=` (not equal), `<`, `<=`, `>`, `>=`.
Logic: `&&` (and), `||` (or), `!` (not).

Example — Codeforces 4A *Watermelon*: can weight `w` be split into two **even** positive parts?
```cpp
if (w % 2 == 0 && w > 2) cout << "YES"; else cout << "NO";
```

> **Common beginner mistake:** `if (x = 5)` instead of `if (x == 5)`. One `=` *assigns* 5 to `x` and is always true.
> `-Wall` warns you about this — another reason to compile with warnings.
> Also: `x % 2 == 1` is **false** for negative odd `x` (because `-3 % 2 == -1`). Test `x % 2 != 0` instead.

---

## 4. Loops

```cpp
for (int i = 1; i <= n; i++) { ... }     // i = 1, 2, ..., n

while (n > 0) {                           // digit sum of n
    sum += n % 10;                        // last digit
    n /= 10;                              // remove last digit
}

for (int i = 1; i <= 100; i++) {
    if (i % 7 == 0) break;                // leave the loop now
    if (i % 2 == 0) continue;             // skip to the next i
    ...
}
```

A loop inside a loop (**nested loop**) runs `n × m` times. With `n = m = 10⁵` that is 10¹⁰ steps — far too slow
(see [page 03](03-how-online-judges-work.md) for how to estimate speed).

**Multiple test cases.** Many problems start with `t`, the number of tests:
```cpp
int t;
cin >> t;
while (t--) {          // runs t times
    int n;
    cin >> n;
    // solve one test, print its answer
}
```

> **Common beginner mistake:** off-by-one errors — looping `i <= n` when you meant `i < n`, or starting at 1 when the
> array starts at 0. Always check the **first** and **last** values of your loop by hand.
> Also: forgetting to **reset** variables (like `sum = 0`) at the start of each test case.

---

## 5. Arrays

```cpp
int a[5] = {4, 1, 7, 3, 9};    // indexes 0, 1, 2, 3, 4
a[0];                          // 4  (first)
a[4];                          // 9  (last)  — a[5] does NOT exist!
```

Useful patterns (all in [`02-loops-and-arrays.cpp`](code/02-loops-and-arrays.cpp)):

* **Counting array** — how many times each value appears:
  ```cpp
  int freq[10] = {};                  // = {} fills with zeros
  for (int x : values) freq[x]++;
  ```
* **Prefix sums** — `pre[i]` = sum of the first `i` elements. Then the sum of `a[l..r]` is `pre[r+1] - pre[l]`, in one step.
* **2D arrays** — `int grid[5][5];` and `grid[row][col]`.

> **Common beginner mistake:** reading `a[n]` or writing past the end. C++ does **not** stop you — it silently
> reads garbage or crashes later (verdict *Runtime Error* or a weird *Wrong Answer*).
> Second mistake: local arrays are **not** zero-filled. `int a[100];` inside `main` contains garbage.
> Write `int a[100] = {};`, or declare big arrays **outside** `main` (global arrays start at 0 and can be much larger).

---

## 6. Strings

```cpp
string s = "hello";
s.size();              // 5
s[0];                  // 'h'
s += " world";         // "hello world"
s.substr(6, 5);        // "world"   (start index, LENGTH)
s.find("wor");         // 6  (or string::npos if not found)
reverse(s.begin(), s.end());
sort(s.begin(), s.end());
to_string(45);         // "45"
stoi("123");           // 123   (stoll for long long)
toupper('a');          // 'A'
```

Strings compare letter by letter like a dictionary: `"apple" < "banana"`, `"app" < "apple"`.
But uppercase letters come before lowercase (`'Z'` is 90, `'a'` is 97), so `"Zebra" < "apple"`.
And `"10" < "9"`, because `'1' < '9'` — strings are not numbers.

Classic tasks in [`03-strings.cpp`](code/03-strings.cpp): *Way Too Long Words* (`"localization"` → `"l10n"`),
*Petya and Strings* (compare ignoring case), *Pangram*, palindrome check, counting letters with `cnt[c - 'a']++`.

> **Common beginner mistake:** `s.substr(2, 5)` means "5 characters starting at index 2", **not** "from index 2 to
> index 5". Another one: `cin >> s` stops at a space; use `getline` for a full line.

---

## 7. Functions

A function is a named piece of code you can reuse.

```cpp
int add(int a, int b) {     // return type, name, parameters
    return a + b;
}

bool isPrime(int n) {
    if (n < 2) return false;
    for (int d = 2; 1LL * d * d <= n; d++)   // only up to sqrt(n)
        if (n % d == 0) return false;
    return true;
}

int main() {
    cout << add(2, 3);      // 5
}
```

Functions make code shorter, easier to test, and easier to explain in an interview ("this helper checks …").

> **Common beginner mistake:** forgetting `return` in a function that should return a value. The program compiles
> (with a warning, if you use `-Wall`) but returns garbage. Read your warnings!

---

## 8. Vectors (resizable arrays)

`vector` is the array you will use 95% of the time.

```cpp
vector<int> v;             // empty
v.push_back(5);            // add at the end -> {5}
v.push_back(3);            // {5, 3}
v.size();                  // 2
v.back();                  // 3
v.pop_back();              // remove the last -> {5}

vector<int> a(n);          // n zeros
vector<int> b(n, -1);      // n copies of -1
vector<vector<int>> g(rows, vector<int>(cols, 0));   // 2D grid

int n; cin >> n;
vector<int> arr(n);
for (int& x : arr) cin >> x;      // read n numbers ("for each x in arr")
```

> **Common beginner mistake:** `vector<int> v; v[0] = 5;` — the vector is empty, so index 0 doesn't exist.
> Use `push_back`, or create it with a size: `vector<int> v(n);`.
> Use `v.at(i)` while debugging: it throws an error on a bad index instead of silently breaking.

---

## 9. Pass by value vs pass by reference

```cpp
void addOneCopy(int x)  { x++; }     // gets a COPY. The caller's variable does not change.
void addOneRef(int& x)  { x++; }     // & = reference. Works on the caller's variable.

int a = 10;
addOneCopy(a);   // a is still 10
addOneRef(a);    // a is now 11
```

For big things (vectors, strings), copying is slow. Pass them as `const&` when you only read them:
```cpp
long long sum(const vector<int>& v) { ... }   // no copy, and the function promises not to change v
```

> **Common beginner mistake:** passing a vector **by value** into a recursive function that runs 10⁵ times. Each
> call copies the whole vector → *Time Limit Exceeded*. Use `&` or `const&`.
> Also: `for (int x : v) x *= 2;` changes copies; you need `for (int& x : v) x *= 2;`.
> See [`04-functions-and-recursion.cpp`](code/04-functions-and-recursion.cpp) and [`05-vectors-and-sorting.cpp`](code/05-vectors-and-sorting.cpp).

---

## 10. Sorting, pairs and structs

```cpp
sort(v.begin(), v.end());                    // small to big
sort(v.begin(), v.end(), greater<int>());    // big to small

pair<int, int> p = {3, 7};                   // p.first == 3, p.second == 7
vector<pair<int,int>> ps;                    // sorts by .first, then by .second

struct Student {                             // your own type with named fields
    string name;
    int score;
};

bool better(const Student& a, const Student& b) {   // "should a come before b?"
    if (a.score != b.score) return a.score > b.score;   // higher score first
    return a.name < b.name;                             // tie: A-Z by name
}
sort(students.begin(), students.end(), better);
```

Other handy tools from the standard library: `reverse`, `*max_element`, `*min_element`,
`accumulate(v.begin(), v.end(), 0LL)` (sum — note `0LL` so the sum is `long long`), `count`,
`binary_search` / `lower_bound` (only on **sorted** data), and `unique` (removes neighbouring duplicates).

> **Common beginner mistake:** `accumulate(v.begin(), v.end(), 0)` — the `0` is an `int`, so the sum is an `int`
> and can overflow. Use `0LL`.
> Another: a comparator must return `false` for equal elements. Writing `>=` instead of `>` can crash `sort`.

---

## 11. Basic recursion

A **recursive** function calls itself on a smaller version of the same problem. It needs:
1. a **base case** that stops (otherwise it calls itself forever and crashes — *stack overflow*), and
2. a **step** that makes the problem smaller.

```cpp
long long factorial(int n) {
    if (n <= 1) return 1;             // base case
    return n * factorial(n - 1);      // smaller problem
}
// factorial(4) = 4 * factorial(3) = 4 * 3 * factorial(2) = 4 * 3 * 2 * factorial(1) = 24
```

Recursion is natural for "try every choice" problems. For example, to split apples into two groups as evenly as
possible (CSES *Apple Division*), each apple goes left **or** right, and the function tries both:
```cpp
long long best(const vector<long long>& w, int i, long long g1, long long g2) {
    if (i == (int)w.size()) return llabs(g1 - g2);        // all apples placed
    return min(best(w, i + 1, g1 + w[i], g2),             // apple i -> group 1
               best(w, i + 1, g1, g2 + w[i]));            // apple i -> group 2
}
```
`n` apples give 2ⁿ ways, so this is fine for `n ≤ 20` (about a million) but hopeless for `n = 50`.

> **Common beginner mistake:** the "naive Fibonacci" `fib(n) = fib(n-1) + fib(n-2)` recomputes the same values
> again and again — about 2ⁿ calls. `fib(50)` would take hours. A simple loop does it instantly. (Remembering
> answers you already computed is called **memoization** — the first step toward dynamic programming.)
> All of this is in [`04-functions-and-recursion.cpp`](code/04-functions-and-recursion.cpp): factorial, Fibonacci,
> gcd, fast power, Tower of Hanoi, all binary strings.

---

## What's next

* The full standard library (`map`, `set`, `unordered_map`, `priority_queue`, `deque`, …) is covered in
  [`dsa/01-complexity-and-cpp-stl`](../dsa/01-complexity-and-cpp-stl/). You will need it from week 2.
* Now read **[03-how-online-judges-work.md](03-how-online-judges-work.md)**.
