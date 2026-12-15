/*
 * Problem : Magnets (Sheet 8 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/G
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : A new group starts exactly when a magnet differs from the previous one
 *           (equal neighbours attract). Answer = 1 + number of changes.
 * Time    : O(n)
 * Tags    : implementation, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string prev, cur;
    int groups = 0;
    for (int i = 0; i < n; i++) {
        cin >> cur;
        if (cur != prev) groups++;
        prev = cur;
    }
    cout << groups << '\n';
    return 0;
}
