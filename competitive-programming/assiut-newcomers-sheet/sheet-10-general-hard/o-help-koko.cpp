/*
 * Problem : Help Koko (Sheet 10 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/O
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Only the last digit matters, so work mod 10. Op 2 multiplies by 10^X -> always 0.
 *           Op 1: sieve for primality, then a * 5^X * 3^X mod 10 with fast power.
 * Time    : O(MAXA log log MAXA + N log X)
 * Tags    : math, number theory, sieve
 */
#include <bits/stdc++.h>
using namespace std;

long long powmod(long long b, long long e, long long m) {
    long long r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXA = 1000000;
    vector<bool> composite(MAXA + 1, false);
    composite[0] = composite[1] = true;
    for (int i = 2; (long long)i * i <= MAXA; i++)
        if (!composite[i])
            for (int j = i * i; j <= MAXA; j += i) composite[j] = true;

    int n, x;
    cin >> n >> x;
    vector<int> a(n), op(n);
    for (auto &v : a) cin >> v;
    for (auto &v : op) cin >> v;

    long long mul = powmod(5, x, 10) * powmod(3, x, 10) % 10;
    for (int i = 0; i < n; i++) {
        if (op[i] == 2) cout << 0;
        else if (composite[a[i]]) cout << -1;
        else cout << a[i] % 10 * mul % 10;
        cout << ' ';
    }
    cout << '\n';
    return 0;
}
