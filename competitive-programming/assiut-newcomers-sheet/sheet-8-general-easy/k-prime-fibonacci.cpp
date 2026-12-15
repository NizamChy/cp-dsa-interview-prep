/*
 * Problem : Prime Fibonacci (Sheet 8 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/K
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Only 50 indices exist, so precompute F_1..F_50 (F_50 ~ 7.8e9, needs long long) and
 *           their primality once by trial division up to sqrt; each query is then O(1).
 * Time    : O(50 * sqrt(F_50) + T)
 * Tags    : math, primes, fibonacci, precomputation
 */
#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long x) {
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long fib[51];
    fib[1] = 0;
    fib[2] = 1;
    for (int i = 3; i <= 50; i++) fib[i] = fib[i - 1] + fib[i - 2];

    bool prime[51];
    for (int i = 1; i <= 50; i++) prime[i] = isPrime(fib[i]);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << (prime[n] ? "prime" : "not prime") << '\n';
    }
    return 0;
}
