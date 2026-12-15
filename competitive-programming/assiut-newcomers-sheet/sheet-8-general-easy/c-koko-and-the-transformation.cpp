/*
 * Problem : Koko And The Transformation (Sheet 8 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/C
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Merging and splitting both keep the total sum, and with them any multiset can be
 *           reshaped into any other with the same sum (merge everything, then split). So compare sums.
 * Time    : O(n + m)
 * Tags    : math, invariant
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    long long sa = 0, sb = 0, x;   // up to 1e5 * 1e4 = 1e9, keep it safe
    for (int i = 0; i < n; i++) { cin >> x; sa += x; }
    for (int i = 0; i < m; i++) { cin >> x; sb += x; }
    cout << (sa == sb ? "Yes" : "No") << '\n';
    return 0;
}
