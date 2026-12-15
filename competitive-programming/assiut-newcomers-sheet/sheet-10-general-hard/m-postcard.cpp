/*
 * Problem : Postcard (Sheet 10 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/M
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Let cnt = number of letters, r = letters followed by '?' or '*'. Reachable lengths are
 *           [cnt - r, cnt], or [cnt - r, inf) if some '*' exists. If k <= cnt, drop (cnt - k)
 *           marked letters; if k > cnt, repeat one starred letter (k - cnt) extra times.
 * Time    : O(|s| + k)
 * Tags    : greedy, strings, constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;
    cin >> s >> k;

    // split into (letter, modifier) pairs; modifier is '?', '*' or 0
    vector<pair<char, char>> items;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '?' || s[i] == '*') items.back().second = s[i];
        else items.push_back({s[i], 0});
    }
    int cnt = items.size(), removable = 0;
    bool star = false;
    for (auto &[c, m] : items) {
        if (m) removable++;
        if (m == '*') star = true;
    }

    if (k < cnt - removable || (k > cnt && !star)) { cout << "Impossible\n"; return 0; }

    string res;
    if (k <= cnt) {
        int toRemove = cnt - k;
        for (auto &[c, m] : items) {
            if (m && toRemove > 0) { toRemove--; continue; }
            res += c;
        }
    } else {
        int extra = k - cnt;
        for (auto &[c, m] : items) {
            res += c;
            if (m == '*' && extra > 0) { res += string(extra, c); extra = 0; }
        }
    }
    cout << res << '\n';
    return 0;
}
