/*
 * Problem : GCD (Sheet 6 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/H
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Euclid's algorithm for the GCD; LCM = A / GCD * B (divide first, fits in long long).
 * Time    : O(log(min(a, b)))
 * Tags    : math, number theory, gcd
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll gcdLL(ll a, ll b) { return b == 0 ? a : gcdLL(b, a % b); }

int main() {
    ll a, b;
    cin >> a >> b;
    ll g = gcdLL(a, b);
    cout << g << " " << a / g * b << "\n";
}
