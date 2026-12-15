/*
 * Problem : Lineland Mail (Sheet 9 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/I
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Cities are sorted: min is the closer neighbour, max is the farther of the two endpoints.
 * Time    : O(n)
 * Tags    : implementation, greedy
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> x(n);
    for (auto &v : x) cin >> v;
    for (int i = 0; i < n; i++) {
        long long mn = LLONG_MAX;
        if (i > 0) mn = min(mn, x[i] - x[i - 1]);
        if (i + 1 < n) mn = min(mn, x[i + 1] - x[i]);
        long long mx = max(x[i] - x[0], x[n - 1] - x[i]);
        cout << mn << ' ' << mx << '\n';
    }
    return 0;
}
