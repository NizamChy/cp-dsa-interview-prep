/*
 * Problem : Product (Sheet 6 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/Q
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Multiply L..R one by one, taking mod M after every step so values stay below 10^10.
 * Time    : O(R - L)
 * Tags    : math, modular arithmetic
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll l, r, m;
    cin >> l >> r >> m;
    ll p = 1 % m;  // handles M = 1
    for (ll i = l; i <= r; i++) p = p * (i % m) % m;
    cout << p << "\n";
}
