/*
 * Problem : George and Accommodation (Sheet 8 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/E
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : A room fits both friends when it has at least two free places: q - p >= 2.
 * Time    : O(n)
 * Tags    : implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        int p, q;
        cin >> p >> q;
        if (q - p >= 2) cnt++;
    }
    cout << cnt << '\n';
    return 0;
}
