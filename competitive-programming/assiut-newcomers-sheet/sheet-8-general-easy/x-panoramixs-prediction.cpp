/*
 * Problem : Panoramix's Prediction (Sheet 8 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/X
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Find the first prime greater than n by trial division and compare it with m.
 * Time    : O(m * sqrt(m))
 * Tags    : math, primes, brute force
 */
#include <bits/stdc++.h>
using namespace std;

bool isPrime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int main() {
    int n, m;
    cin >> n >> m;
    int next = n + 1;
    while (!isPrime(next)) next++;
    cout << (next == m ? "YES" : "NO") << '\n';
    return 0;
}
