/*
 * Problem : Two Squares (Sheet 10 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/L
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Moving along the diagonal with speed S shifts each coordinate by S*t/sqrt(2). The
 *           overlap is a square of side L - |S1-S2|*t/sqrt(2), so
 *           t = (L - sqrt(q)) * sqrt(2) / |S1 - S2|.
 * Time    : O(Q)
 * Tags    : math, geometry
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, s1, s2;
    cin >> L >> s1 >> s2;
    long double dv = fabsl((long double)(s1 - s2));
    int q;
    cin >> q;
    cout << fixed << setprecision(9);
    while (q--) {
        long long area;
        cin >> area;
        long double t = ((long double)L - sqrtl((long double)area)) * sqrtl(2.0L) / dv;
        cout << (double)t << '\n';
    }
    return 0;
}
