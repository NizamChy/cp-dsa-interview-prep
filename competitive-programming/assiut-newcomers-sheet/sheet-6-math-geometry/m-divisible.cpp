/*
 * Problem : Divisible (Sheet 6 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/M
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : N has up to 10^4 digits, so read it as a string and compute N mod X digit by digit (Horner).
 * Time    : O(|N|)
 * Tags    : math, big numbers, modular arithmetic
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    string n;
    ll x;
    cin >> n >> x;
    ll r = 0;
    for (char c : n) r = (r * 10 + (c - '0')) % x;
    cout << (r == 0 ? "YES" : "NO") << "\n";
}
