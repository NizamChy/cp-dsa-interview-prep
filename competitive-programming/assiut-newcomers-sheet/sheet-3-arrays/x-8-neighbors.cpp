/*
 * Problem : 8 Neighbors (Sheet 3 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/X
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Check the up to 8 surrounding cells that lie inside the grid; any '.' among them means no.
 * Time    : O(N * M)
 * Tags    : arrays, 2d arrays, grid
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
    int x, y;
    cin >> x >> y;
    x--, y--;
    bool ok = true;
    for (int dx = -1; dx <= 1; dx++)
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int r = x + dx, c = y + dy;
            if (r < 0 || r >= n || c < 0 || c >= m) continue;
            if (g[r][c] != 'x') ok = false;
        }
    cout << (ok ? "yes" : "no") << '\n';
    return 0;
}
