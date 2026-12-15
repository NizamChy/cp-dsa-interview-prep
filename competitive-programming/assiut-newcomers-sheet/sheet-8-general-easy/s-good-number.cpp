/*
 * Problem : Good Number (Sheet 8 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/S
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : For each number mark which digits appear, then check that all of 0..k are marked.
 * Time    : O(n * digits)
 * Tags    : implementation, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    int good = 0;
    for (int i = 0; i < n; i++) {
        string a;
        cin >> a;
        bool seen[10] = {};
        for (char c : a) seen[c - '0'] = true;
        bool ok = true;
        for (int d = 0; d <= k; d++)
            if (!seen[d]) ok = false;
        if (ok) good++;
    }
    cout << good << '\n';
    return 0;
}
