# 20 · Strings

Most string questions are solved with hashing, two pointers or sliding windows (see the earlier
folders). This folder is about the **classic linear-time string algorithms** - KMP / prefix function,
Z-function, Manacher, rolling hashes - and the **careful-parsing** questions Google loves
(atoi, text justification, compression), where the difficulty is getting every edge case right.
The runnable companion is [`problems/string-algorithms.cpp`](problems/string-algorithms.cpp).

## Beginner intuition

**Analogy: reading a word search with a good memory.** You look for `"abab"` in a long text. The naive
reader, after a mismatch, slides the word one step and re-reads from scratch. The KMP reader
remembers *what it has just read*: if it matched `"aba"` and then failed, it knows the text ends with
`"aba"`, and `"a"` (the end of `"aba"`) is also the start of the word, so it continues as if it had
already matched `"a"`. It never re-reads a text character.

That "how much can I keep" number is the **prefix function**: `pi[i]` = length of the longest proper
prefix of `s[0..i]` that is also a suffix of it (a "border").

**Dry run: prefix function of `s = "aabaaab"`.** `k` is the current border length.

| i | s[i] | start k (= pi[i-1]) | what happens | pi[i] |
|---|---|---|---|---|
| 0 | a | - | by definition | 0 |
| 1 | a | 0 | s[1] == s[0] -> k = 1 | 1 |
| 2 | b | 1 | s[2] != s[1] -> k = pi[0] = 0; s[2] != s[0] | 0 |
| 3 | a | 0 | s[3] == s[0] -> k = 1 | 1 |
| 4 | a | 1 | s[4] == s[1] -> k = 2 | 2 |
| 5 | a | 2 | s[5] != s[2] -> k = pi[1] = 1; s[5] == s[1] -> k = 2 | 2 |
| 6 | b | 2 | s[6] == s[2] -> k = 3 | 3 |

Row 5 is the whole trick: on a mismatch we do not restart at 0, we jump to the next-shorter border.

**Rolling hash analogy: a fingerprint.** Treat a string as a number in base B (`"abc"` -> `a·B² + b·B + c`)
modulo a big prime. Sliding a window one step is "drop the left digit, shift, add the right digit" in
O(1), so comparing two substrings becomes comparing two numbers.

## Signals in a problem statement

* "find pattern in text", "first occurrence", "count occurrences" -> KMP or Z.
* "period", "repeated block", "border", "prefix that is also a suffix" -> prefix function.
* "palindromic prefix / substring", "longest palindrome" -> Manacher (or KMP on `s + '#' + rev(s)`).
* "longest repeated / common substring", "compare many substrings" -> rolling hash (+ binary search),
  or suffix array.
* "parse", "format", "justify", "compress", "valid number" -> careful simulation; enumerate edge cases first.

## Templates

```cpp
vector<int> prefixFunction(const string& s) {          // pi[i] = longest proper border of s[0..i]
    vector<int> pi(s.size());
    for (int i = 1; i < (int)s.size(); ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}
// Pattern search: run prefixFunction on pat + '#' + text; every pi == |pat| is a match.

vector<int> zFunction(const string& s) {               // z[i] = LCP(s, s[i..]); z[0] = n
    int n = s.size(); vector<int> z(n); if (n) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

// Polynomial hash mod 2^61-1: hash(l, r) = pre[r] - pre[l] * B^(r-l)   (all mod M, 128-bit multiply)
```

Manacher and a complete hashing struct are in `string-algorithms.cpp`.

## Which algorithm when?

| Need | Use | Why |
|---|---|---|
| Find one pattern in a text | KMP or Z on `pat + '#' + text` | O(n + m) worst case, no randomness |
| Smallest period / borders | prefix function | `period = n - pi[n-1]` |
| Longest palindromic substring | Manacher | O(n); expand-around-center is O(n²) but fine for n ≤ 1000 |
| Compare arbitrary substrings many times | rolling hash | O(1) per comparison after O(n) setup |
| Longest repeated substring | binary search + hash, or suffix array + LCP | monotone in length |
| Many patterns at once | Aho-Corasick (trie + failure links = KMP on a trie) | O(total + matches) |
| Sorted suffixes, distinct substrings | suffix array (O(n log n)) / suffix automaton | heavy, rarely in interviews |

## Complexity

All four core algorithms build in O(n). KMP search is O(n + m). Hash comparisons are O(1) with O(n)
preprocessing; binary search + hashing is O(n log n).

## Common pitfalls

* **Hash collisions:** with mod ~1e9 and ~10^5 substrings, the birthday bound makes a collision likely.
  Use mod 2^61 - 1, two independent mods, or verify matches by direct comparison.
* Negative values after subtracting hashes: add `MOD` before reducing.
* Forgetting the separator in `pat + '#' + text` (the border can then span both parts).
* `std::string::find` is fine in interviews for a single search, but its worst case is O(n·m).
* `s.size() - 1` when `s` is empty underflows (`size_t`). Cast to `int` first.
* `isdigit(c)` / `isalpha(c)` on negative `char` values is undefined - cast to `unsigned char`.
* String concatenation in a loop (`s = s + t`) is O(n²); use `+=` or reserve.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 28 | [Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) | Easy | [0028-find-the-index-of-the-first-occurrence-in-a-string.cpp](problems/0028-find-the-index-of-the-first-occurrence-in-a-string.cpp) | KMP |
| 214 | [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) | Hard | [0214-shortest-palindrome.cpp](problems/0214-shortest-palindrome.cpp) | pi of `s + '#' + rev(s)` |
| 459 | [Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/) | Easy | [0459-repeated-substring-pattern.cpp](problems/0459-repeated-substring-pattern.cpp) | period `n - pi[n-1]` divides n |
| 686 | [Repeated String Match](https://leetcode.com/problems/repeated-string-match/) | Medium | [0686-repeated-string-match.cpp](problems/0686-repeated-string-match.cpp) | only q or q+1 copies matter |
| 1044 | [Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/) | Hard | [1044-longest-duplicate-substring.cpp](problems/1044-longest-duplicate-substring.cpp) | binary search + Rabin-Karp |
| 443 | [String Compression](https://leetcode.com/problems/string-compression/) | Medium | [0443-string-compression.cpp](problems/0443-string-compression.cpp) | read/write pointers in place |
| 8 | [String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/) | Medium | [0008-string-to-integer-atoi.cpp](problems/0008-string-to-integer-atoi.cpp) | state machine + pre-multiply overflow check |
| 68 | [Text Justification](https://leetcode.com/problems/text-justification/) | Hard | [0068-text-justification.cpp](problems/0068-text-justification.cpp) | greedy packing, spaces / gaps |
| - | String algorithms toolkit | Reference | [string-algorithms.cpp](problems/string-algorithms.cpp) | prefix function, Z, Manacher, hashing |

## Practice ladder

1. [LeetCode 796 - Rotate String](https://leetcode.com/problems/rotate-string/) - goal occurs in `s + s`
2. [CSES 1753 - String Matching](https://cses.fi/problemset/task/1753) - count occurrences with KMP or Z
3. [CSES 1732 - Finding Borders](https://cses.fi/problemset/task/1732) - walk the pi chain
4. [LeetCode 1392 - Longest Happy Prefix](https://leetcode.com/problems/longest-happy-prefix/) - `pi[n-1]` directly
5. [CSES 1733 - Finding Periods](https://cses.fi/problemset/task/1733) - Z-function
6. [LeetCode 5 - Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) - expand around center, then Manacher
7. [Codeforces 126B - Password](https://codeforces.com/problemset/problem/126/B) - border that also occurs in the middle
8. [CSES 1111 - Longest Palindrome](https://cses.fi/problemset/task/1111) - Manacher for n = 10^6
9. [LeetCode 1316 - Distinct Echo Substrings](https://leetcode.com/problems/distinct-echo-substrings/) - rolling hash

## Interview Q&A

**Q: Why is KMP linear even though it has a nested while loop?**
A: `k` increases by at most 1 per character and every iteration of the inner loop decreases it, so the
total number of decreases is at most the total number of increases: O(n) amortized.

**Q: KMP vs Z-function - which would you use?**
A: They are interchangeable for pattern search. Prefix function is natural for borders/periods and
streaming text (it needs only the pattern's table); Z is often easier to reason about for "compare
every suffix with the prefix".

**Q: How do you make Rabin-Karp safe from collisions?**
A: Large modulus (2^61 - 1) with a random base, or two moduli; for correctness-critical code, verify
each hash hit by comparing characters (expected O(1) extra per real match).

**Q: Why binary search on length for Longest Duplicate Substring?**
A: If a length-L substring repeats, its length-(L-1) prefix repeats too. The predicate is monotone, so
O(log n) checks of O(n) each.

**Q: How would you find the longest palindromic substring, and what is the optimal complexity?**
A: Expand around each of the 2n-1 centers in O(n²); Manacher reuses mirrored radii inside the rightmost
palindrome for O(n).

**Q: What edge cases would you test for atoi?**
A: Empty string, only spaces, sign without digits, "+-1", leading zeros, letters after digits, values at
exactly INT_MAX / INT_MIN, and values just past them.

**Q: How do you search for many patterns at once (e.g. a banned-word list)?**
A: Aho-Corasick: a trie of the patterns plus failure links (the prefix function generalized to a trie).
One pass over the text in O(text + total pattern length + matches).

**Q: What is the time complexity of `s.substr` and `s1 == s2`?**
A: Both are linear in length. Taking substrings inside a loop silently adds a factor of n.

## Follow-ups Google likes

* Text justification: "now minimize the raggedness" -> DP over line breaks (cost = sum of squared slack).
* Pattern matching with wildcards `?` -> FFT or bitset tricks; with `*` -> DP / greedy.
* Streaming input (text does not fit in memory): KMP processes one character at a time with O(m) state.
* Longest common substring of two strings: hash + binary search, or suffix automaton.
* Unicode / UTF-8: a "character" may be several bytes - clarify the alphabet first.
