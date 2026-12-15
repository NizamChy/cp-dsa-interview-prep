/*
 * Problem : Summation of its divisors (Sheet 6 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/G
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Divisors come in pairs (i, N/i) with i <= sqrt(N); add both, counting a square root once.
 * Time    : O(sqrt(n))
 * Tags    : math, number theory, divisors
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll n;
    cin >> n;
    ll sum = 0;
    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    cout << sum << "\n";
}
