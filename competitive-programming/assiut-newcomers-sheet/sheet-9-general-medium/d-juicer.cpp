/*
 * Problem : Juicer (Sheet 9 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/D
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Skip oranges larger than b, accumulate the rest; whenever the waste exceeds d, count an emptying and reset.
 * Time    : O(n)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long b, d;
    cin >> n >> b >> d;
    long long waste = 0;
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        if (a > b) continue;
        waste += a;
        if (waste > d) { cnt++; waste = 0; }
    }
    cout << cnt << '\n';
    return 0;
}
