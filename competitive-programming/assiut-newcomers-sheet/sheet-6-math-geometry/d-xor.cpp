/*
 * Problem : Xor (Sheet 6 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/D
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : F1 = A, F2 = B, Fn = F(n-1) xor F(n-2); the sequence repeats A, B, A^B with period 3.
 * Time    : O(1)
 * Tags    : math, bitmasks, periodicity
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b, q;
    cin >> a >> b >> q;
    ll r = q % 3;
    if (r == 1) cout << a << "\n";
    else if (r == 2) cout << b << "\n";
    else cout << (a ^ b) << "\n";
}
