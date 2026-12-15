/*
 * Problem : Drawing Task (Sheet 9 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/A
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Apply every fill directly on the grid in order; later fills overwrite earlier ones. Corners may come in any order, so normalise with min/max.
 * Time    : O(q * n * m)
 * Tags    : implementation, simulation, 2d arrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vector<string> g(n, string(m, '.'));
    while (q--) {
        int r1, c1, r2, c2;
        char c;
        cin >> r1 >> c1 >> r2 >> c2 >> c;
        if (r1 > r2) swap(r1, r2);
        if (c1 > c2) swap(c1, c2);
        for (int i = r1 - 1; i < r2; i++)
            for (int j = c1 - 1; j < c2; j++) g[i][j] = c;
    }
    for (auto &row : g) cout << row << '\n';
    return 0;
}
