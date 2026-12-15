/*
 * Problem : Base Converssion (Sheet 7 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/E
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Recurse on n/2 first, then print n%2: the remainders come out in reverse division order, which is the binary form.
 * Time    : O(log n) per test
 * Tags    : recursion, binary
 */
#include <bits/stdc++.h>
using namespace std;

void to_binary(int n) {
    if (n == 0) return;
    to_binary(n / 2);
    cout << n % 2;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;   // n >= 1, so at least one digit is printed
        to_binary(n);
        cout << '\n';
    }
}
