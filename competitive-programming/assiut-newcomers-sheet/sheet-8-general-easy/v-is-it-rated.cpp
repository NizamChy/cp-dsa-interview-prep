/*
 * Problem : Is it rated? (Sheet 8 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/V
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Any changed rating -> rated. Otherwise, if the ratings are not non-increasing down the
 *           standings -> unrated (a rated round would have changed something). Else -> maybe.
 * Time    : O(n)
 * Tags    : implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    bool changed = false, sorted = true;
    int prev = INT_MAX;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        if (a != b) changed = true;
        if (a > prev) sorted = false;
        prev = a;
    }
    if (changed) cout << "rated\n";
    else if (!sorted) cout << "unrated\n";
    else cout << "maybe\n";
    return 0;
}
