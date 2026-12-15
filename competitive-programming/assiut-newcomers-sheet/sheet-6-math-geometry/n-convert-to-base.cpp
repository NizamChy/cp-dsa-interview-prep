/*
 * Problem : Convert to Base (Sheet 6 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/N
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : T=1: Horner's rule over the digits (0-9, A-Z). T=2: repeated division by X, collecting remainders in reverse.
 * Time    : O(log n)
 * Tags    : math, number systems
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int digitValue(char c) {
    if (isdigit(c)) return c - '0';
    return toupper(c) - 'A' + 10;
}

int main() {
    int t;
    string n;
    ll x;
    cin >> t >> n >> x;
    if (t == 1) {
        ll v = 0;  // at most 35^10 < 2^63
        for (char c : n) v = v * x + digitValue(c);
        cout << v << "\n";
    } else {
        ll v = stoll(n);
        string s;
        while (v > 0) {
            int d = v % x;
            s += (char)(d < 10 ? '0' + d : 'A' + d - 10);
            v /= x;
        }
        if (s.empty()) s = "0";
        reverse(s.begin(), s.end());
        cout << s << "\n";
    }
}
