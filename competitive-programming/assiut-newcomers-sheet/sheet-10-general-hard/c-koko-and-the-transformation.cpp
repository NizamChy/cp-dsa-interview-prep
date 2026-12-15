/*
 * Problem : Koko And The Transformation (Sheet 10 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/C
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Merge and split both keep the total sum, and with them we can merge everything into
 *           one value and split it into any multiset (zeros included). So the answer is sum(a) == sum(b).
 * Time    : O(n + m)
 * Tags    : math, invariants
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    long long sa = 0, sb = 0, x;
    for (int i = 0; i < n; i++) { cin >> x; sa += x; }
    for (int i = 0; i < m; i++) { cin >> x; sb += x; }
    cout << (sa == sb ? "Yes" : "No") << '\n';
    return 0;
}
