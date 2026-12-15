/*
 * Problem : T-primes (Sheet 9 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/U
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Exactly three divisors means x = p^2 for a prime p. Sieve primes up to 1e6 and test the exact integer square root.
 * Time    : O(1e6 log log 1e6 + n)
 * Tags    : math, number theory, sieve
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int LIM = 1000000;
    vector<bool> isPrime(LIM + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; (long long)i * i <= LIM; i++)
        if (isPrime[i])
            for (int j = i * i; j <= LIM; j += i) isPrime[j] = false;
    int n;
    cin >> n;
    while (n--) {
        long long x;
        cin >> x;
        long long r = sqrtl((long double)x);
        while (r * r > x) r--;
        while ((r + 1) * (r + 1) <= x) r++;  // fix floating error
        cout << (r * r == x && isPrime[r] ? "YES" : "NO") << '\n';
    }
    return 0;
}
