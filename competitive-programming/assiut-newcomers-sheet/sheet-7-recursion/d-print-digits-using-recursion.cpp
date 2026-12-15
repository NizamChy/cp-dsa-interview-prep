/*
 * Problem : Print Digits using Recursion (Sheet 7 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/D
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Recurse on n/10 first, then print n%10, so digits come out left to right. N = 0 prints 0.
 * Time    : O(digits) per test
 * Tags    : recursion, digits
 */
#include <bits/stdc++.h>
using namespace std;

void digits(int n) {
    if (n < 10) { cout << n; return; }
    digits(n / 10);
    cout << ' ' << n % 10;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        digits(n);
        cout << '\n';
    }
}
