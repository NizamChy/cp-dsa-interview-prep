# 19 · Math and Number Theory

"Math" interview questions rarely need deep theory. They test whether you can **turn a statement
into the right formula**, simulate carefully (matrices, digits), and **avoid overflow**. Contest-style
number theory (primes, gcd, modular arithmetic, combinatorics) shows up in Google rounds as
"count the ways mod 1e9+7", "is it prime", or a geometry check with cross products.
The runnable companion is [`problems/nt-toolkit.cpp`](problems/nt-toolkit.cpp).

## Beginner intuition

**Analogy for gcd: tiling a floor.** You want the largest square tile that exactly covers a
48 x 18 room. Lay as many 18 x 18 squares as fit (two), and a 12 x 18 strip is left; the tile must
also tile that strip. Repeat on the leftover: that is Euclid's algorithm, `gcd(a, b) = gcd(b, a % b)`.

| step | a | b | a % b |
|---|---|---|---|
| 1 | 48 | 18 | 12 |
| 2 | 18 | 12 | 6 |
| 3 | 12 | 6 | 0 |
| 4 | 6 | 0 | stop -> gcd = 6 |

**Analogy for fast power: doubling a recipe.** To make 13 portions you do not cook one at a time.
Cook 1, double to 2, double to 4, double to 8, and combine the batches 8 + 4 + 1 = 13 (13 is `1101` in
binary). Computing `3^13`:

| bit of 13 (low -> high) | current base | multiply into answer? | answer |
|---|---|---|---|
| 1 | 3^1 = 3 | yes | 3 |
| 0 | 3^2 = 9 | no | 3 |
| 1 | 3^4 = 81 | yes | 243 |
| 1 | 3^8 = 6561 | yes | 1 594 323 |

Four squarings instead of twelve multiplications: `O(log n)`.

**Sieve dry run (primes up to 20):** start with 2..20 all "maybe prime".
Cross out multiples of 2 from 4: `4 6 8 10 12 14 16 18 20`. Next survivor 3: cross from 9: `9 15`
(12 and 18 already gone). Next survivor 5: 5 x 5 = 25 > 20, stop. Survivors: `2 3 5 7 11 13 17 19`.

## Signals in a problem statement

* "**return the answer modulo 10^9 + 7**" -> modular arithmetic, maybe factorials and inverses.
* "count primes", "smallest prime factor", "number of divisors" -> sieve.
* "n up to 10^9 / 10^18" with a closed form -> O(1)/O(log n) formula or fast exponentiation.
* "divisible", "repeating", "cycle" -> gcd/lcm, pigeonhole, cycle detection.
* Points / lines / squares -> integer geometry with cross products and gcd-normalized directions.
* Matrix "rotate / spiral / in place" -> careful index simulation.

## Templates

```cpp
long long gcd(long long a, long long b) { return b ? gcd(b, a % b) : llabs(a); }   // or std::gcd
long long lcm(long long a, long long b) { return a / gcd(a, b) * b; }              // divide first

long long powMod(long long b, long long e, long long m) {
    long long r = 1 % m; b %= m; if (b < 0) b += m;
    for (; e > 0; e >>= 1, b = b * b % m) if (e & 1) r = r * b % m;
    return r;
}
long long inv(long long a, long long p) { return powMod(a, p - 2, p); }   // p prime

// nCr mod p: fact[i] = i! ; invFact[n] = inv(fact[n]); invFact[i-1] = invFact[i] * i
long long nCr(int n, int r) { return r < 0 || r > n ? 0 : fact[n] * invFact[r] % MOD * invFact[n - r] % MOD; }
```

Full tested versions (extended Euclid, spf sieve, factorization, phi) live in `nt-toolkit.cpp`.

## Modular arithmetic rules

* `(a + b) % m`, `(a - b + m) % m`, `(a * b) % m` - reduce after every operation.
* **Division is not allowed directly**: multiply by the modular inverse. It exists iff `gcd(a, m) = 1`.
  For prime `m`: `a^(m-2)` (Fermat). Otherwise: extended Euclid.
* In C++ `-7 % 3 == -1`. Normalise with `((x % m) + m) % m`.
* Two values below `1e9+7` multiply to about `1e18` - fits in `long long` (max ~9.2e18) but **not** in `int`.
  For 64-bit moduli use `__int128`.
* `1e9 + 7` is prime and `2 * (1e9 + 7)` still fits in `int`, which is why problems use it.

## Overflow checklist

* `int` max ~2.1e9; `long long` ~9.2e18. `n * n` for `n = 1e5` already overflows `int` -> `1LL * n * n`.
* `abs(INT_MIN)` and `-INT_MIN` overflow; widen first (LeetCode 50, 7).
* Compare `a > LIMIT / b` instead of `a * b > LIMIT`.
* `mid = lo + (hi - lo) / 2`.

## Primes and divisors

* Trial division to `sqrt(n)`: `O(sqrt n)` per number. Sieve: all primes to `N` in `O(N log log N)`.
* Smallest-prime-factor sieve: factor any `x <= N` in `O(log x)`.
* Number of divisors of `p1^a1 ... pk^ak` is `(a1 + 1)...(ak + 1)`; numbers up to 1e9 have at most 1344 divisors.
* There are about `N / ln N` primes below `N` (78 498 below 10^6).
* Euler phi: count of `1..n` coprime to `n`; `a^phi(m) = 1 (mod m)` when `gcd(a, m) = 1`.

## Combinatorics, probability, expected value

* `C(n, r) = n! / (r! (n - r)!)`; Pascal: `C(n, r) = C(n-1, r-1) + C(n-1, r)` (use for small n or non-prime mod).
* Stars and bars: ways to put `n` identical balls in `k` boxes = `C(n + k - 1, k - 1)`.
* Inclusion-exclusion: `|A ∪ B| = |A| + |B| - |A ∩ B|`.
* **Linearity of expectation**: `E[X + Y] = E[X] + E[Y]` even when X and Y are dependent. Break a count
  into indicator variables (e.g. expected fixed points of a random permutation = n · 1/n = 1).
* Geometric distribution: expected tries until a success of probability `p` is `1/p`
  (coupon collector: `n · (1 + 1/2 + ... + 1/n)`).
* Probability mod p: represent `a/b` as `a · inv(b) mod p`.
* Uniform random sampling: reservoir sampling (one pass), Fisher-Yates shuffle.

## Geometry basics

* Cross product of `u = (x1, y1)` and `v = (x2, y2)`: `x1 * y2 - y1 * x2`. Sign gives orientation:
  `> 0` counter-clockwise (left turn), `< 0` clockwise, `0` collinear. Uses only integers - no precision issues.
* Twice the area of a triangle is `|cross(b - a, c - a)|`; polygon area by the shoelace formula.
* Segments intersect iff the orientations straddle (plus collinear-overlap special cases).
* Represent a line's direction as `(dx, dy) / gcd` with a fixed sign instead of a floating slope (LeetCode 149).
* Squared distances avoid `sqrt` when you only compare.

## Complexity

| Operation | Cost |
|---|---|
| gcd / extended gcd | O(log min(a, b)) |
| fast power / Fermat inverse | O(log e) |
| sieve up to N | O(N log log N) |
| factor with spf | O(log x) |
| factorial tables | O(N) build, O(1) per nCr |

## Common pitfalls

* Forgetting to reduce mod after **every** multiplication; subtraction producing negatives.
* `pow()` from `<cmath>` returns `double` - wrong for exact integers above 2^53.
* Floating-point slopes and `==` on doubles; use integers/rationals or an epsilon.
* Off-by-one in "less than n" vs "at most n" (LeetCode 204).
* Matrix problems: mixing up rows/columns; non-square input.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 54 | [Spiral Matrix](https://leetcode.com/problems/spiral-matrix/) | Medium | [0054-spiral-matrix.cpp](problems/0054-spiral-matrix.cpp) | four shrinking walls |
| 73 | [Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/) | Medium | [0073-set-matrix-zeroes.cpp](problems/0073-set-matrix-zeroes.cpp) | row 0 / col 0 as markers + 2 flags |
| 202 | [Happy Number](https://leetcode.com/problems/happy-number/) | Easy | [0202-happy-number.cpp](problems/0202-happy-number.cpp) | Floyd cycle detection |
| 66 | [Plus One](https://leetcode.com/problems/plus-one/) | Easy | [0066-plus-one.cpp](problems/0066-plus-one.cpp) | carry from the right |
| 50 | [Pow(x, n)](https://leetcode.com/problems/powx-n/) | Medium | [0050-powx-n.cpp](problems/0050-powx-n.cpp) | binary exponentiation, widen INT_MIN |
| 43 | [Multiply Strings](https://leetcode.com/problems/multiply-strings/) | Medium | [0043-multiply-strings.cpp](problems/0043-multiply-strings.cpp) | digit i*j lands at i+j, i+j+1 |
| 2013 | [Detect Squares](https://leetcode.com/problems/detect-squares/) | Medium | [2013-detect-squares.cpp](problems/2013-detect-squares.cpp) | same-column corner fixes the square |
| 204 | [Count Primes](https://leetcode.com/problems/count-primes/) | Medium | [0204-count-primes.cpp](problems/0204-count-primes.cpp) | Eratosthenes from p*p |
| 172 | [Factorial Trailing Zeroes](https://leetcode.com/problems/factorial-trailing-zeroes/) | Medium | [0172-factorial-trailing-zeroes.cpp](problems/0172-factorial-trailing-zeroes.cpp) | count factors of 5 |
| 149 | [Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/) | Hard | [0149-max-points-on-a-line.cpp](problems/0149-max-points-on-a-line.cpp) | gcd-normalized directions per anchor |
| - | Number-theory toolkit | Reference | [nt-toolkit.cpp](problems/nt-toolkit.cpp) | gcd, ext-gcd, powmod, inverse, nCr, spf sieve, phi |

## Practice ladder

1. [LeetCode 9 - Palindrome Number](https://leetcode.com/problems/palindrome-number/) - digit manipulation without strings
2. [LeetCode 1979 - Find Greatest Common Divisor of Array](https://leetcode.com/problems/find-greatest-common-divisor-of-array/) - Euclid
3. [CSES 1095 - Exponentiation](https://cses.fi/problemset/task/1095) - fast modular power
4. [Codeforces 230B - T-primes](https://codeforces.com/problemset/problem/230/B) - sieve + perfect squares
5. [CSES 1713 - Counting Divisors](https://cses.fi/problemset/task/1713) - divisor sieve / spf
6. [LeetCode 365 - Water and Jug Problem](https://leetcode.com/problems/water-and-jug-problem/) - Bezout: reachable iff gcd divides target
7. [CSES 1079 - Binomial Coefficients](https://cses.fi/problemset/task/1079) - factorials + inverse factorials
8. [CSES 1081 - Common Divisors](https://cses.fi/problemset/task/1081) - count multiples per divisor

## Interview Q&A

**Q: Why does Euclid's algorithm run in O(log n)?**
A: After two steps the larger number at least halves (if `b <= a/2` then `a % b < b <= a/2`, otherwise
`a % b = a - b < a/2`). The worst case is consecutive Fibonacci numbers.

**Q: How do you divide under a modulus?**
A: Multiply by the modular inverse. For a prime modulus use Fermat `a^(p-2)`; otherwise extended Euclid,
which only works if `gcd(a, m) = 1`.

**Q: How would you compute C(n, k) mod 1e9+7 for many queries with n up to 10^6?**
A: Precompute factorials and inverse factorials in O(n) (one Fermat inverse, then
`invFact[i-1] = invFact[i] * i`), then each query is O(1).

**Q: Why start the sieve inner loop at p*p?**
A: Smaller multiples `k*p` with `k < p` have a prime factor smaller than p, so they were already crossed
out. That also lets the outer loop stop at `sqrt(N)`.

**Q: How do you check if three points are collinear without floating point?**
A: Cross product of `(b - a)` and `(c - a)` equals 0. Use 64-bit integers.

**Q: How would you generate a uniformly random point inside a circle?**
A: Rejection sampling from the bounding square (expected 4/π ≈ 1.27 tries), or polar coordinates with
radius `R * sqrt(u)` - plain `R * u` clusters points near the centre.

**Q: What is the expected number of rolls of a fair die until you see a 6?**
A: Geometric with p = 1/6, so 6. In general `1/p`.

**Q: How do you detect overflow when you cannot use a wider type?**
A: Check before the operation: `a > (INT_MAX - b)` for addition, `a > INT_MAX / b` for multiplication.

**Q: How do you rotate an n x n matrix 90° clockwise in place?**
A: Transpose, then reverse each row (or rotate four cells at a time layer by layer).

## Follow-ups Google likes

* Pow(x, n) for matrices: Fibonacci in O(log n) by matrix exponentiation.
* Count primes up to 10^12 / in a range [L, R]: segmented sieve.
* Multiply Strings for huge inputs: Karatsuba / FFT; what base to use (10^4 per limb).
* Max points on a line when points can repeat: count duplicates of the anchor separately.
* Random sampling: reservoir sampling, weighted random pick with prefix sums + binary search.
