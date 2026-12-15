/*
 * Problem : Smallest Product (Sheet 10 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/G
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : x^N > prod(A)  <=>  log(x) > mean of log(A_i). Compute the mean in long double
 *           (Kahan summation), start just below exp(mean) and step up to the first x that is
 *           strictly larger; a tiny epsilon makes the "exactly equal" case count as not enough.
 * Time    : O(N)
 * Tags    : math, logarithms, precision
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long double sum = 0, comp = 0;  // Kahan summation keeps the rounding error tiny
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        long double y = logl((long double)a) - comp;
        long double t = sum + y;
        comp = (t - sum) - y;
        sum = t;
    }
    long double mean = sum / n;
    const long double EPS = 1e-15L;  // consecutive x differ by >= 1e-10 in log, far above EPS

    long long x = max(1LL, (long long)floorl(expl(mean)) - 2);
    while (!(logl((long double)x) > mean + EPS)) x++;
    cout << x << '\n';
    return 0;
}
