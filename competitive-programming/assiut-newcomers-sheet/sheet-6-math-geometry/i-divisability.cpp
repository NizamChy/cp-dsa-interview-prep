/*
 * Problem : Divisability (Sheet 6 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/I
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Multiples of X in [lo, hi] are X*k for k in [ceil(lo/X), floor(hi/X)]; sum them with the series formula.
 * Time    : O(1)
 * Tags    : math, arithmetic series
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b, x;
    cin >> a >> b >> x;
    if (a > b) swap(a, b);
    ll k1 = (a + x - 1) / x, k2 = b / x;
    __int128 ans = 0;
    if (k1 <= k2) ans = (__int128)(k1 + k2) * (k2 - k1 + 1) / 2 * x;
    cout << (ll)ans << "\n";
}
