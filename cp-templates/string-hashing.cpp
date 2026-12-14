/*
 * Template : Polynomial rolling hash modulo the Mersenne prime 2^61 - 1
 *
 * Usage    : u64 base = randomBase();           // pick ONCE per run, random to defeat anti-hash tests
 *            StringHash h(s, base);
 *            h.get(l, r)                        // hash of s[l..r)   (half-open), O(1)
 *            Compare substrings of DIFFERENT strings only if both hashes use the same base.
 * Why 2^61-1: a single 61-bit modulus makes the collision probability ~ n^2 / 2^61 per comparison set,
 *            so no double hashing is needed; multiplication uses __int128.
 * When     : Substring equality in O(1), longest repeated substring (binary search + hash set,
 *            LeetCode 1044), distinct substrings, Rabin-Karp, palindrome checks with a reversed copy,
 *            longest common prefix of two suffixes via binary search.
 * Complexity: O(n) build, O(1) per substring hash.
 * Pitfalls : Map characters to values >= 1 (we add 1) so "a" and "aa"-style zero-prefix collisions vanish;
 *            never use an unmodded 64-bit overflow hash (Thue-Morse strings break it).
 */
#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
const u64 HMOD = (1ULL << 61) - 1;

u64 mulmodH(u64 a, u64 b) {  // a, b < HMOD
    __uint128_t c = (__uint128_t)a * b;
    u64 lo = (u64)(c & HMOD), hi = (u64)(c >> 61);
    u64 r = lo + hi;  // since 2^61 = 1 (mod 2^61 - 1)
    if (r >= HMOD) r -= HMOD;
    return r;
}

u64 randomBase() {
    // In a contest seed with the clock: mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    // Fixed here so the self-test is reproducible.
    static mt19937_64 rng(20240601);
    return rng() % (HMOD - 1000) + 500;
}

struct StringHash {
    vector<u64> h, pw;
    StringHash(const string& s, u64 base) : h(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); i++) {
            h[i + 1] = (mulmodH(h[i], base) + (u64)(unsigned char)s[i] + 1) % HMOD;
            pw[i + 1] = mulmodH(pw[i], base);
        }
    }
    u64 get(int l, int r) const {  // hash of s[l..r)
        return (h[r] + HMOD - mulmodH(h[l], pw[r - l])) % HMOD;
    }
};

// Example application: length of the longest substring that occurs at least twice (binary search + hashing).
int longestRepeated(const string& s, u64 base) {
    StringHash hs(s, base);
    int n = (int)s.size(), lo = 0, hi = n - 1;  // answer in [0, n-1]
    auto occursTwice = [&](int len) {
        unordered_set<u64> seen;
        for (int i = 0; i + len <= n; i++)
            if (!seen.insert(hs.get(i, i + len)).second) return true;
        return false;
    };
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (occursTwice(mid)) lo = mid;
        else hi = mid - 1;
    }
    return max(lo, 0);
}

int main() {
    u64 base = randomBase();
    // Hand tests
    {
        string s = "abracadabra";
        StringHash h(s, base);
        assert(h.get(0, 4) == h.get(7, 11));  // "abra"
        assert(h.get(0, 4) != h.get(1, 5));   // "abra" vs "brac"
        assert(h.get(3, 3) == h.get(5, 5));   // empty strings
        StringHash t("cadab", base);
        assert(t.get(0, 5) == h.get(4, 9));   // same base -> comparable across strings
        assert(longestRepeated("banana", base) == 3);  // "ana"
        assert(longestRepeated("abcd", base) == 0);
        assert(longestRepeated("aaaa", base) == 3);
    }
    // Palindrome check with a reversed copy
    {
        string s = "xabacabay";
        string r(s.rbegin(), s.rend());
        int n = (int)s.size();
        StringHash hs(s, base), hr(r, base);
        auto isPal = [&](int l, int rr) { return hs.get(l, rr) == hr.get(n - rr, n - l); };  // s[l..rr)
        assert(isPal(1, 8));   // "abacaba"
        assert(!isPal(0, 8));  // "xabacaba"
        assert(isPal(4, 5));
    }
    // Random tests: hash equality <=> substring equality
    mt19937 rng(1618);
    for (int iter = 0; iter < 100; iter++) {
        int n = rng() % 14 + 1;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        StringHash h(s, base);
        for (int l1 = 0; l1 <= n; l1++)
            for (int r1 = l1; r1 <= n; r1++)
                for (int l2 = 0; l2 + (r1 - l1) <= n; l2++) {
                    int r2 = l2 + (r1 - l1);
                    bool same = s.compare(l1, r1 - l1, s, l2, r2 - l2) == 0;
                    assert((h.get(l1, r1) == h.get(l2, r2)) == same);
                }
        // longestRepeated vs brute force
        int best = 0;
        for (int len = 1; len < n; len++)
            for (int i = 0; i + len <= n; i++)
                for (int j = i + 1; j + len <= n; j++)
                    if (s.compare(i, len, s, j, len) == 0) best = max(best, len);
        assert(longestRepeated(s, base) == best);
    }
    cout << "string-hashing: OK\n";
    return 0;
}
