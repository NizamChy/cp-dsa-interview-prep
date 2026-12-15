/*
 * Problem : Prime checking (Sheet 6 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/B
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Trial division by every i with i*i <= N (at most 10^6 steps); 1 is not prime.
 * Time    : O(sqrt(n))
 * Tags    : math, number theory, primes
 */
#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int main() {
    long long n;
    cin >> n;
    cout << (isPrime(n) ? "YES" : "NO") << "\n";
}
