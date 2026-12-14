/*
 * Problem : String algorithms toolkit (not a LeetCode problem)
 * Link    : https://cp-algorithms.com/string/
 * Pattern : Strings
 * Level   : Reference
 *
 * Task    : Prefix function (KMP), Z-function, Manacher and polynomial hashing, each checked
 *           against a brute force on random strings (fixed seed).
 * Idea    : * Prefix function pi[i]: longest proper border of s[0..i]. The next border candidate
 *             after k is pi[k-1] (a border of a border is a border), so each step only walks
 *             down that chain; k rises by at most 1 per character -> O(n) amortized.
 *           * Z-function z[i]: longest common prefix of s and s[i..]. Keep the rightmost match
 *             window [l, r); inside it s[i..r) equals s[i-l..r-l), so z[i-l] is a free lower
 *             bound and we only extend past r - r only moves forward -> O(n).
 *           * Manacher: same "reuse the mirror inside the rightmost palindrome" trick for
 *             palindrome radii around every center -> O(n).
 *           * Polynomial hash h(s) = sum s[i] * B^(n-1-i) mod (2^61 - 1): any substring hash in
 *             O(1) from prefix hashes; equal strings always hash equal, unequal ones collide with
 *             probability about n / 2^61.
 * Time    : all O(n) to build; hash queries O(1)      Space : O(n)
 * Pitfalls: Z[0] convention (here n); Manacher odd/even centers; hash subtraction underflow and
 *           128-bit multiply.
 */
#include <bits/stdc++.h>
using namespace std;

// ---------- prefix function ----------
vector<int> prefixFunction(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

vector<int> kmpFindAll(const string& text, const string& pat) {  // start indices
    vector<int> res;
    if (pat.empty()) return res;
    vector<int> pi = prefixFunction(pat);
    int m = pat.size();
    for (int i = 0, k = 0; i < (int)text.size(); ++i) {
        while (k > 0 && text[i] != pat[k]) k = pi[k - 1];
        if (text[i] == pat[k]) ++k;
        if (k == m) { res.push_back(i - m + 1); k = pi[k - 1]; }
    }
    return res;
}

// ---------- Z-function ----------
vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {  // [l, r) is the rightmost match window
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

// ---------- Manacher ----------
// d1[i]: number of odd palindromes centered at i (radius incl. center): s[i-d1+1 .. i+d1-1].
// d2[i]: number of even palindromes centered between i-1 and i: s[i-d2 .. i+d2-1].
pair<vector<int>, vector<int>> manacher(const string& s) {
    int n = s.size();
    vector<int> d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
        d1[i] = k--;
        if (i + k > r) { l = i - k; r = i + k; }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        d2[i] = k--;
        if (i + k > r) { l = i - k - 1; r = i + k; }
    }
    return {d1, d2};
}

string longestPalindrome(const string& s) {
    auto [d1, d2] = manacher(s);
    int bestStart = 0, bestLen = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (2 * d1[i] - 1 > bestLen) { bestLen = 2 * d1[i] - 1; bestStart = i - d1[i] + 1; }
        if (2 * d2[i] > bestLen) { bestLen = 2 * d2[i]; bestStart = i - d2[i]; }
    }
    return s.substr(bestStart, bestLen);
}

// ---------- polynomial hashing mod 2^61 - 1 ----------
struct StringHash {
    static constexpr uint64_t MOD = (1ULL << 61) - 1;
    static uint64_t mulMod(uint64_t a, uint64_t b) {
        __uint128_t c = (__uint128_t)a * b;
        uint64_t r = (uint64_t)(c & MOD) + (uint64_t)(c >> 61);
        r = (r & MOD) + (r >> 61);
        if (r >= MOD) r -= MOD;
        return r;
    }
    vector<uint64_t> pre, pw;
    explicit StringHash(const string& s, uint64_t base = 1000003ULL)
        : pre(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); ++i) {
            uint64_t h = mulMod(pre[i], base) + (unsigned char)s[i];
            pre[i + 1] = h >= MOD ? h - MOD : h;
            pw[i + 1] = mulMod(pw[i], base);
        }
    }
    uint64_t get(int l, int r) const {  // hash of s[l..r)
        uint64_t h = pre[r] + MOD - mulMod(pre[l], pw[r - l]);
        return h >= MOD ? h - MOD : h;
    }
};

// ---------- brute forces ----------
vector<int> brutePrefix(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 0; i < n; ++i)
        for (int k = i; k >= 1; --k)
            if (s.compare(0, k, s, i - k + 1, k) == 0) { pi[i] = k; break; }
    return pi;
}

vector<int> bruteZ(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    for (int i = 0; i < n; ++i)
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
    return z;
}

bool isPal(const string& s, int l, int len) {
    for (int a = l, b = l + len - 1; a < b; ++a, --b)
        if (s[a] != s[b]) return false;
    return true;
}

int main() {
    // fixed examples
    assert((prefixFunction("aabaaab") == vector<int>{0, 1, 0, 1, 2, 2, 3}));
    assert((prefixFunction("abcabcd") == vector<int>{0, 0, 0, 1, 2, 3, 0}));
    assert((zFunction("aaabaab") == vector<int>{7, 2, 1, 0, 2, 1, 0}));
    assert((zFunction("abacaba") == vector<int>{7, 0, 1, 0, 3, 0, 1}));
    assert(zFunction("").empty());
    assert((kmpFindAll("aaaaa", "aa") == vector<int>{0, 1, 2, 3}));  // overlapping matches
    assert(kmpFindAll("abc", "d").empty());
    assert(longestPalindrome("babad").size() == 3);
    assert(longestPalindrome("cbbd") == "bb");
    assert(longestPalindrome("a") == "a");
    assert(longestPalindrome("forgeeksskeegfor") == "geeksskeeg");

    mt19937 rng(20240601);
    for (int iter = 0; iter < 400; ++iter) {
        int n = 1 + rng() % 15;
        int sigma = 1 + rng() % 3;  // tiny alphabets create many repeats
        string s;
        for (int i = 0; i < n; ++i) s.push_back(static_cast<char>('a' + rng() % sigma));

        assert((prefixFunction(s) == brutePrefix(s)));
        assert((zFunction(s) == bruteZ(s)));

        auto [d1, d2] = manacher(s);
        for (int i = 0; i < n; ++i) {
            int b1 = 0;
            while (i - b1 >= 0 && i + b1 < n && isPal(s, i - b1, 2 * b1 + 1)) ++b1;
            assert(d1[i] == b1);
            int b2 = 0;
            while (i - b2 - 1 >= 0 && i + b2 < n && isPal(s, i - b2 - 1, 2 * b2 + 2)) ++b2;
            assert(d2[i] == b2);
        }

        string pat;
        int m = 1 + rng() % 3;
        for (int i = 0; i < m; ++i) pat.push_back(static_cast<char>('a' + rng() % sigma));
        vector<int> expect;
        for (int i = 0; i + m <= n; ++i) if (s.compare(i, m, pat) == 0) expect.push_back(i);
        assert((kmpFindAll(s, pat) == expect));

        StringHash h(s);
        for (int l1 = 0; l1 < n; ++l1)
            for (int l2 = 0; l2 < n; ++l2)
                for (int len = 1; l1 + len <= n && l2 + len <= n; ++len) {
                    bool same = s.compare(l1, len, s, l2, len) == 0;
                    assert((h.get(l1, l1 + len) == h.get(l2, l2 + len)) == same);
                }
    }
    cout << "string-algorithms: OK\n";
}
