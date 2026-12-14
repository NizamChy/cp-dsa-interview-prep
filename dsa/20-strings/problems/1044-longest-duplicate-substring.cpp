/*
 * Problem : Longest Duplicate Substring (LeetCode 1044)
 * Link    : https://leetcode.com/problems/longest-duplicate-substring/
 * Pattern : Strings (binary search on length + Rabin-Karp rolling hash)
 * Level   : Hard
 *
 * Task    : Return any longest substring that occurs at least twice in s (occurrences may
 *           overlap), or "" if none exists.
 * Idea    : If some length L has a repeated substring, then every shorter length does too (take
 *           a prefix of both copies). That monotonicity lets us binary search on L. To test one L
 *           in O(n), hash every window of length L with a polynomial rolling hash and look for a
 *           repeated hash value. We use modulus 2^61 - 1 (collisions ~ n^2 / 2^61, negligible),
 *           and on a hash hit we also compare the actual characters, so the answer is always
 *           correct even if a collision happens. Brute force over all pairs is O(n^3).
 * Time    : O(n log n) expected      Space : O(n)
 * Pitfalls: Overflow in the hash multiply (needs 128-bit product); a small modulus like 1e9+7
 *           with n = 3e4 gives ~n^2/1e9 ~ 1 expected collision per check - always verify or
 *           double-hash; the empty answer.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static constexpr uint64_t MOD = (1ULL << 61) - 1;
    static constexpr uint64_t BASE = 911382323ULL;

    static uint64_t mulMod(uint64_t a, uint64_t b) {
        __uint128_t c = (__uint128_t)a * b;
        uint64_t r = (uint64_t)(c & MOD) + (uint64_t)(c >> 61);
        r = (r & MOD) + (r >> 61);
        if (r >= MOD) r -= MOD;
        return r;
    }

    string s;
    vector<uint64_t> pre, pw;  // pre[i] = hash of s[0..i-1], pw[i] = BASE^i

    uint64_t windowHash(int start, int len) const {
        uint64_t sub = mulMod(pre[start], pw[len]);
        uint64_t h = pre[start + len] + MOD - sub;
        return h >= MOD ? h - MOD : h;
    }

    int findRepeat(int len) const {  // start of a repeated window of this length, or -1
        int n = s.size();
        unordered_map<uint64_t, vector<int>> seen;
        seen.reserve(2 * n);
        for (int i = 0; i + len <= n; ++i) {
            vector<int>& starts = seen[windowHash(i, len)];
            for (int j : starts)
                if (s.compare(j, len, s, i, len) == 0) return i;
            starts.push_back(i);
        }
        return -1;
    }

public:
    string longestDupSubstring(string str) {
        s = str;
        int n = s.size();
        pre.assign(n + 1, 0);
        pw.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            uint64_t h = mulMod(pre[i], BASE) + (unsigned char)s[i];
            pre[i + 1] = h >= MOD ? h - MOD : h;
            pw[i + 1] = mulMod(pw[i], BASE);
        }
        int lo = 1, hi = n - 1, bestStart = -1, bestLen = 0;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int at = findRepeat(mid);
            if (at >= 0) { bestStart = at; bestLen = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        return bestStart < 0 ? "" : s.substr(bestStart, bestLen);
    }
};

static int bruteLongestDup(const string& s) {
    int n = s.size();
    for (int len = n - 1; len >= 1; --len)
        for (int i = 0; i + len <= n; ++i)
            for (int j = i + 1; j + len <= n; ++j)
                if (s.compare(i, len, s, j, len) == 0) return len;
    return 0;
}

static int occurrences(const string& s, const string& t) {
    int c = 0;
    for (size_t pos = s.find(t); pos != string::npos; pos = s.find(t, pos + 1)) ++c;
    return c;
}

int main() {
    Solution sol;
    assert(sol.longestDupSubstring("banana") == "ana");
    assert(sol.longestDupSubstring("abcd") == "");        // edge: nothing repeats
    assert(sol.longestDupSubstring("aa") == "a");
    assert(sol.longestDupSubstring("aaaaa") == "aaaa");   // overlapping copies count
    assert(sol.longestDupSubstring("x") == "");           // edge: length 1

    mt19937 rng(12345);
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + rng() % 12;
        string t;
        for (int i = 0; i < n; ++i) t.push_back(static_cast<char>('a' + rng() % 2));
        string got = sol.longestDupSubstring(t);
        assert((int)got.size() == bruteLongestDup(t));
        if (!got.empty()) assert(occurrences(t, got) >= 2);
    }
    cout << "1044-longest-duplicate-substring: OK\n";
}
