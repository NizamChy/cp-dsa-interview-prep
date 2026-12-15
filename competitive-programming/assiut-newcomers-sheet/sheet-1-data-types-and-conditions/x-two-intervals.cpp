/*
 * Problem : Two intervals (Sheet 1 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/X
 * Source  : Assiut newcomers Sheet #1 (data types and conditions)
 * Idea    : The intersection starts at the larger left end and stops at the smaller right end;
 *           it is empty when that start is past that end.
 * Time    : O(1)
 * Tags    : math, intervals, conditions
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long l1, r1, l2, r2;
    cin >> l1 >> r1 >> l2 >> r2;
    long long l = max(l1, l2), r = min(r1, r2);
    if (l > r) cout << -1 << '\n';
    else cout << l << ' ' << r << '\n';
    return 0;
}
