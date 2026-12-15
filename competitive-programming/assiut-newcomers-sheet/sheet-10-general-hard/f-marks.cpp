/*
 * Problem : Marks (Sheet 10 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/F
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Find the best mark of every subject, then count students who reach that best
 *           mark in at least one subject.
 * Time    : O(n * m)
 * Tags    : implementation, arrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (auto &row : g) cin >> row;

    vector<char> best(m, '0');
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) best[j] = max(best[j], g[i][j]);

    int successful = 0;
    for (int i = 0; i < n; i++) {
        bool ok = false;
        for (int j = 0; j < m; j++)
            if (g[i][j] == best[j]) ok = true;
        successful += ok;
    }
    cout << successful << '\n';
    return 0;
}
