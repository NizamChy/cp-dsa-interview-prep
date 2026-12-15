/*
 * Problem : Olesya and Rodion (Sheet 9 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/T
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : For t<10 print digit t repeated n times. For t=10 print 1 followed by n-1 zeros, impossible when n=1.
 * Time    : O(n)
 * Tags    : constructive, math
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, t;
    cin >> n >> t;
    if (t == 10) {
        if (n == 1) cout << -1 << '\n';
        else cout << '1' << string(n - 1, '0') << '\n';
    } else {
        cout << string(n, char('0' + t)) << '\n';
    }
    return 0;
}
