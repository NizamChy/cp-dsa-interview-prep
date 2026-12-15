/*
 * Problem : Hard Compare (Sheet 1 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/Z
 * Source  : Assiut newcomers Sheet #1 (data types and conditions)
 * Idea    : Compare logarithms B*log(A) vs D*log(C). Exact ties (A^B == C^D) are detected with
 *           integers first: after dividing B, D by their gcd, equality needs A = t^d and C = t^b.
 * Time    : O(log)
 * Tags    : math, logarithms, number theory
 */
#include <bits/stdc++.h>
using namespace std;

// t^e capped at LIM+1 so it never overflows
long long capPow(long long t, long long e, long long LIM) {
    long long r = 1;
    for (long long i = 0; i < e; i++) {
        r *= t;
        if (r > LIM) return LIM + 1;
    }
    return r;
}

int main() {
    long long A, B, C, D;
    cin >> A >> B >> C >> D;
    if (A == 1) { cout << "NO\n"; return 0; }   // 1 > C^D is impossible
    if (C == 1) { cout << "YES\n"; return 0; }  // A^B >= 2 > 1
    long long g = __gcd(B, D), b = B / g, d = D / g;
    const long long LIM = 10000000;
    // A, C <= 1e7 < 2^24, so A = t^d with t >= 2 needs d <= 23 (same for b)
    if (b <= 24 && d <= 24) {
        long long t0 = llroundl(powl((long double)A, 1.0L / d));
        for (long long t = max(2LL, t0 - 1); t <= t0 + 1; t++)
            if (capPow(t, d, LIM) == A && capPow(t, b, LIM) == C) { cout << "NO\n"; return 0; }
    }
    long double lhs = (long double)b * logl((long double)A);
    long double rhs = (long double)d * logl((long double)C);
    cout << (lhs > rhs ? "YES" : "NO") << '\n';
    return 0;
}
