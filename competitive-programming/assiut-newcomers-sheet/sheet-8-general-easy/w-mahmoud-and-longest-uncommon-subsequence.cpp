/*
 * Problem : Mahmoud and Longest Uncommon Subsequence (Sheet 8 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/W
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : If a == b every subsequence is shared -> -1. Otherwise the longer string (or either one
 *           when lengths are equal) is itself not a subsequence of the other -> max length.
 * Time    : O(|a| + |b|)
 * Tags    : strings, observation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    cin >> a >> b;
    if (a == b) cout << -1 << '\n';
    else cout << max(a.size(), b.size()) << '\n';
    return 0;
}
