/*
 * Template : Prefix function (KMP) and Z-function, pattern search in O(n + m)
 *
 * Usage    : prefixFunction(s)[i] = length of the longest proper prefix of s[0..i] that is also a suffix of it
 *            zFunction(s)[i]      = length of the longest common prefix of s and s[i..]  (z[0] = |s|)
 *            kmpSearch(text, pat) = all start indices where pat occurs in text (overlaps included)
 *            zSearch(text, pat)   = same, via Z on pat + '\x01' + text
 * Applications:
 *            - Shortest period of s: p = n - pi[n-1]; s is a repetition iff n % p == 0 (LeetCode 459).
 *            - Shortest Palindrome (LeetCode 214): pi of s + '#' + reverse(s).
 *            - Count occurrences of every prefix, string compression, find needle (LeetCode 28).
 * Complexity: O(n) for both functions, O(n + m) for search.
 * Pitfalls : The separator must not occur in either string. Empty pattern -> define the answer yourself.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> prefixFunction(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

vector<int> zFunction(const string& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {  // [l, r) = rightmost segment matching a prefix
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

vector<int> kmpSearch(const string& text, const string& pat) {
    vector<int> res;
    int m = (int)pat.size();
    if (m == 0) return res;
    vector<int> pi = prefixFunction(pat);
    for (int i = 0, k = 0; i < (int)text.size(); i++) {
        while (k > 0 && text[i] != pat[k]) k = pi[k - 1];
        if (text[i] == pat[k]) k++;
        if (k == m) {
            res.push_back(i - m + 1);
            k = pi[k - 1];
        }
    }
    return res;
}

vector<int> zSearch(const string& text, const string& pat) {
    vector<int> res;
    int m = (int)pat.size();
    if (m == 0) return res;
    vector<int> z = zFunction(pat + '\x01' + text);
    for (int i = 0; i < (int)text.size(); i++)
        if (z[m + 1 + i] >= m) res.push_back(i);
    return res;
}

int main() {
    // Hand tests
    assert((prefixFunction("aabaaab") == vector<int>{0, 1, 0, 1, 2, 2, 3}));
    assert((prefixFunction("abcabcd") == vector<int>{0, 0, 0, 1, 2, 3, 0}));
    assert((zFunction("aaabaab") == vector<int>{7, 2, 1, 0, 2, 1, 0}));
    assert((zFunction("abacaba") == vector<int>{7, 0, 1, 0, 3, 0, 1}));
    assert((kmpSearch("abababa", "aba") == vector<int>{0, 2, 4}));
    assert((zSearch("abababa", "aba") == vector<int>{0, 2, 4}));
    assert(kmpSearch("abc", "abcd").empty() && zSearch("", "a").empty());
    assert(prefixFunction("").empty() && zFunction("").empty());
    {
        // period: "abcabcabc" -> 3, "abcab" -> 3 but not a full repetition
        auto pi = prefixFunction("abcabcabc");
        assert(9 - pi[8] == 3);
        auto pi2 = prefixFunction("abcab");
        assert(5 - pi2[4] == 3 && 5 % 3 != 0);
    }
    // Random tests against brute force over a tiny alphabet
    mt19937 rng(314159);
    auto randStr = [&](int len) {
        string s;
        for (int i = 0; i < len; i++) s += char('a' + rng() % 2);
        return s;
    };
    for (int iter = 0; iter < 500; iter++) {
        string s = randStr(rng() % 15 + 1);
        int n = (int)s.size();
        vector<int> pi = prefixFunction(s), z = zFunction(s);
        for (int i = 0; i < n; i++) {
            int best = 0;
            for (int len = 1; len <= i; len++)
                if (s.compare(0, len, s, i - len + 1, len) == 0) best = len;
            assert(pi[i] == best);
            int lcp = 0;
            while (i + lcp < n && s[lcp] == s[i + lcp]) lcp++;
            assert(z[i] == lcp);
        }
        string text = randStr(rng() % 30), pat = randStr(rng() % 4 + 1);
        vector<int> expect;
        for (int i = 0; i + (int)pat.size() <= (int)text.size(); i++)
            if (text.compare(i, pat.size(), pat) == 0) expect.push_back(i);
        assert(kmpSearch(text, pat) == expect);
        assert(zSearch(text, pat) == expect);
    }
    cout << "kmp-z-function: OK\n";
    return 0;
}
