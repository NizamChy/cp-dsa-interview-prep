# 18 · Bit Manipulation

An `int` is not just a number, it is **32 independent switches**. Bit manipulation treats those
switches directly with `&  |  ^  ~  <<  >>`. Interviewers use it to test whether you understand how
integers are stored (two's complement, overflow, signed vs unsigned shifts) and whether you can
spot an O(1)-memory trick such as "XOR cancels pairs".

## Beginner intuition

**Analogy: a row of light switches.** Picture 8 light switches on a wall, numbered 0 (rightmost) to 7.
The number 13 is the wall with switches 0, 2 and 3 turned on: `0000 1101` (8 + 4 + 1).

* `a & b` (AND) - a switch is on only if it is on in **both** walls. Good for *testing* or *keeping* switches.
* `a | b` (OR) - on if on in **either** wall. Good for *turning on* switches.
* `a ^ b` (XOR) - on if the two walls **disagree**. Flip a switch twice and it is back where it started,
  which is why `x ^ x = 0`.
* `x << k` - slide every switch k places left (multiply by 2^k); `x >> k` - slide right (divide by 2^k).

**Dry run: XOR finds the lonely number in `[4, 1, 2, 1, 2]` (LeetCode 136).**

| step | value read | value (binary) | running XOR (binary) | running XOR |
|---|---|---|---|---|
| start | - | - | `000` | 0 |
| 1 | 4 | `100` | `100` | 4 |
| 2 | 1 | `001` | `101` | 5 |
| 3 | 2 | `010` | `111` | 7 |
| 4 | 1 | `001` | `110` | 6 (the 1 cancelled) |
| 5 | 2 | `010` | `100` | 4 (the 2 cancelled) |

Every value that appears twice flips its switches on and then off again, so only the lonely 4 survives.

**Dry run: `x & (x - 1)` removes the lowest set bit.** Take `x = 12 = 1100`:

```
x       = 1100
x - 1   = 1011   (the lowest 1 becomes 0, every 0 below it becomes 1)
x & x-1 = 1000   -> the lowest set bit is gone
```

Repeat until `x == 0` and you have counted the set bits (LeetCode 191) in as many steps as there are 1s.

## Signals in a problem statement

* "**O(1) extra space**" with "every element appears twice / three times except one".
* "**without using `+` or `-`**", "add two numbers with bit operations".
* Inputs that are small sets: `n <= 20` items -> a subset fits in an int mask (2^20 ~ 10^6 states).
* "power of two", "count set bits", "reverse bits", "Hamming distance", "XOR of a range / subarray".
* Flags or permissions packed into one integer; "toggle", "on/off" states for BFS over states.

## Core facts and templates

### Two's complement

A signed 32-bit `int` stores `-x` as `~x + 1`. Consequences:

* `-1` is all ones (`0xFFFFFFFF`); `INT_MIN = 0x80000000` has no positive counterpart (`-INT_MIN` overflows).
* `x >> 1` on a **negative signed** number is an arithmetic shift (copies the sign bit in), so
  `while (x) x >>= 1;` never ends for negatives. **Convert to `unsigned` before looping over bits.**
* Left-shifting a negative signed value, or shifting by >= the bit width, is undefined behaviour
  (C++17). Use `1u << b` / `1ULL << b`, never `1 << 31` or `1 << 40`.

### Masks

```cpp
bool isSet  = (x >> b) & 1;      // test bit b
x |=  (1u << b);                 // set bit b
x &= ~(1u << b);                 // clear bit b
x ^=  (1u << b);                 // toggle bit b
unsigned low  = x & (~x + 1);    // == x & -x : isolate the lowest set bit (12 -> 4)
x &= x - 1;                      // clear the lowest set bit
bool pow2 = x > 0 && (x & (x - 1)) == 0;
unsigned allOnes = (1u << k) - 1;          // k low bits set (k < 32)
```

`x & -x` is the heart of the Fenwick tree (folder 21).

### GCC builtins and `<bitset>`

| Need | Builtin (unsigned) | 64-bit version |
|---|---|---|
| number of set bits | `__builtin_popcount(x)` | `__builtin_popcountll` |
| trailing zeros (x != 0) | `__builtin_ctz(x)` | `__builtin_ctzll` |
| leading zeros (x != 0) | `__builtin_clz(x)` | `__builtin_clzll` |
| floor(log2 x) | `31 - __builtin_clz(x)` | `63 - __builtin_clzll(x)` |

`ctz`/`clz` of 0 are undefined. C++20 has `std::popcount`, `std::countr_zero`, `std::bit_width`.
`std::bitset<N>` gives `count()`, `test()`, shifts and fast `&` over N bits (N/64 words).

### Enumerating subsets and submasks

```cpp
for (int mask = 0; mask < (1 << n); ++mask)            // every subset of n items
    for (int i = 0; i < n; ++i) if (mask >> i & 1) { /* item i is in */ }

for (int sub = mask; sub > 0; sub = (sub - 1) & mask)  // every non-empty submask of mask
    { /* ... */ }                                      // add sub = 0 separately if needed
```

Iterating submasks of **every** mask costs `O(3^n)` in total (each item is: not in mask / in mask
but not in sub / in both).

### XOR tricks

* `a ^ a = 0`, `a ^ 0 = a`, order does not matter -> pairs cancel (136, 268).
* Swap without a temp: `a ^= b; b ^= a; a ^= b;` (breaks if `a` and `b` are the same variable).
* Prefix XOR: `xor(l..r) = px[r + 1] ^ px[l]`, exactly like prefix sums.
* Two lonely numbers (LeetCode 260): XOR all -> `a ^ b`; its lowest set bit splits the array into two
  groups, each holding one lonely value.
* `xor(0..n)` has period 4: `n, 1, n + 1, 0` for `n % 4 == 0, 1, 2, 3`.

## Complexity

Bit operations are O(1). Loops over bits are O(w) with w = 32 or 64 (often stated as O(1)).
Subset enumeration is O(2^n · n); submask enumeration over all masks is O(3^n).

## Common pitfalls

* **Operator precedence:** `x & 1 == 0` parses as `x & (1 == 0)`. Always parenthesise: `(x & 1) == 0`.
* `1 << 31` overflows `int`; `1 << 32` is UB; use `1u`/`1ULL`.
* Right shift on negative signed numbers; mixing `int` and `unsigned` in comparisons.
* Off-by-one on bit indices (bit 0 is the least significant).
* Forgetting `INT_MIN` in "reverse / negate / abs" problems.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 136 | [Single Number](https://leetcode.com/problems/single-number/) | Easy | [0136-single-number.cpp](problems/0136-single-number.cpp) | XOR cancels pairs |
| 191 | [Number of 1 Bits](https://leetcode.com/problems/number-of-1-bits/) | Easy | [0191-number-of-1-bits.cpp](problems/0191-number-of-1-bits.cpp) | `x &= x - 1` per set bit |
| 338 | [Counting Bits](https://leetcode.com/problems/counting-bits/) | Easy | [0338-counting-bits.cpp](problems/0338-counting-bits.cpp) | `bits[i] = bits[i >> 1] + (i & 1)` |
| 190 | [Reverse Bits](https://leetcode.com/problems/reverse-bits/) | Easy | [0190-reverse-bits.cpp](problems/0190-reverse-bits.cpp) | pop/push 32 bits; mask swaps |
| 268 | [Missing Number](https://leetcode.com/problems/missing-number/) | Easy | [0268-missing-number.cpp](problems/0268-missing-number.cpp) | XOR indices with values |
| 371 | [Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) | Medium | [0371-sum-of-two-integers.cpp](problems/0371-sum-of-two-integers.cpp) | `a ^ b` + carry `(a & b) << 1` |
| 7 | [Reverse Integer](https://leetcode.com/problems/reverse-integer/) | Medium | [0007-reverse-integer.cpp](problems/0007-reverse-integer.cpp) | overflow check before `r * 10` |
| 201 | [Bitwise AND of Numbers Range](https://leetcode.com/problems/bitwise-and-of-numbers-range/) | Medium | [0201-bitwise-and-of-numbers-range.cpp](problems/0201-bitwise-and-of-numbers-range.cpp) | common binary prefix |
| 137 | [Single Number II](https://leetcode.com/problems/single-number-ii/) | Medium | [0137-single-number-ii.cpp](problems/0137-single-number-ii.cpp) | per-bit count mod 3 (`ones`/`twos`) |

## Practice ladder

Easy to hard, same pattern:

1. [LeetCode 231 - Power of Two](https://leetcode.com/problems/power-of-two/) - `x & (x - 1)`
2. [LeetCode 461 - Hamming Distance](https://leetcode.com/problems/hamming-distance/) - popcount of XOR
3. [Codeforces 579A - Raising Bacteria](https://codeforces.com/problemset/problem/579/A) - answer is a popcount
4. [Codeforces 1097B - Petr and a Combination Lock](https://codeforces.com/problemset/problem/1097/B) - enumerate 2^n sign masks
5. [CSES 1623 - Apple Division](https://cses.fi/problemset/task/1623) - subset enumeration with masks
6. [LeetCode 260 - Single Number III](https://leetcode.com/problems/single-number-iii/) - split by lowest set bit of `a ^ b`
7. [LeetCode 477 - Total Hamming Distance](https://leetcode.com/problems/total-hamming-distance/) - count per bit position
8. [LeetCode 421 - Maximum XOR of Two Numbers in an Array](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) - greedy bit-by-bit with a prefix set or binary trie

## Interview Q&A

**Q: What is two's complement and why do computers use it?**
A: `-x` is stored as `~x + 1`. Addition and subtraction then use the same circuit for signed and
unsigned values, and there is a single zero. The range is asymmetric: `[-2^31, 2^31 - 1]`.

**Q: Why does `x & (x - 1)` clear the lowest set bit?**
A: Subtracting 1 turns the lowest 1 into 0 and every 0 below it into 1; bits above are unchanged. AND
with the original keeps the upper bits and zeroes the changed part.

**Q: How do you check if a number is a power of two?**
A: `x > 0 && (x & (x - 1)) == 0` - a power of two has exactly one set bit. The `x > 0` guards 0 and negatives.

**Q: What is the difference between `>>` on signed and unsigned values?**
A: Unsigned shifts in zeros (logical). Signed negative values are implementation-defined before C++20
and in practice arithmetic (sign bit copied). So loop over bits on `unsigned`.

**Q: Count set bits for all numbers 0..n faster than n popcounts?**
A: DP: `bits[i] = bits[i >> 1] + (i & 1)`, O(n) total (LeetCode 338).

**Q: Every element appears 3 times except one. Why does XOR not work and what does?**
A: XOR only cancels even counts. Count each bit position mod 3; the `ones/twos` masks do the same
counting for all 32 bits in parallel. Generalises to "k times": count mod k.

**Q: How many submasks does enumeration visit, summed over all masks of n bits?**
A: `3^n`, because each bit is in one of three states (out of mask, in mask only, in both).

**Q: How would you add two numbers without `+`?**
A: Loop: `sum = a ^ b`, `carry = (a & b) << 1` (shift on unsigned), until carry is 0. At most 32 rounds.

**Q: When is a bitset better than `vector<bool>` or `vector<int>`?**
A: When you need bulk operations (`&`, `|`, shifts) over many bits: a bitset does 64 bits per machine
word, giving a 64x speedup for things like subset-sum reachability (`dp |= dp << w`).

## Follow-ups Google likes

* "The function is called millions of times" (190/191): precompute an 8-bit or 16-bit lookup table.
* "Find the two numbers that appear once" (260) or "the one that appears once when others appear k times".
* "Now the input is a stream / does not fit in memory": XOR and per-bit counts are streaming-friendly.
* Bitmask DP for small n (TSP over <= 20 cities, assigning tasks to people) - see the DP folders.
* "Maximum XOR pair / subarray": binary trie over bits from the most significant down.
