/*
 * Problem : New Words (Sheet 4 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/U
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Count e, g, y, p, t ignoring case; each copy of EGYPT needs one of each, so answer is the minimum count.
 * Time    : O(|S|)
 * Tags    : strings, counting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    long long cnt[26] = {};
    for (char c : s) cnt[tolower(c) - 'a']++;
    long long ans = LLONG_MAX;
    for (char c : string("egypt")) ans = min(ans, cnt[c - 'a']);
    cout << ans << '\n';
    return 0;
}
