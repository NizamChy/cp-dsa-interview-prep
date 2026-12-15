/*
 * Problem : From S To T (Sheet 10 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/U
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : We can only insert, so s must be a subsequence of t, and every letter missing from s
 *           must be available in p: count_t(c) <= count_s(c) + count_p(c) for all c.
 * Time    : O(|s| + |t| + |p|) per query
 * Tags    : strings, greedy, two pointers
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        string s, t, p;
        cin >> s >> t >> p;
        // subsequence check
        size_t i = 0;
        for (char c : t)
            if (i < s.size() && s[i] == c) i++;
        bool ok = (i == s.size());

        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        for (char c : p) cnt[c - 'a']++;
        for (char c : t) cnt[c - 'a']--;
        for (int c = 0; c < 26; c++)
            if (cnt[c] < 0) ok = false;

        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
