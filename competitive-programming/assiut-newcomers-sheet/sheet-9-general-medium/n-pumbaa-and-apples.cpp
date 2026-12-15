/*
 * Problem : Pumbaa And Apples (Sheet 9 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/N
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Never move the table: keep row and column index maps and swap entries of the maps; a query reads a[row[x]][col[y]].
 * Time    : O(n * m + k)
 * Tags    : implementation, data structures
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) cin >> a[i][j];
    vector<int> row(n + 1), col(m + 1);
    iota(row.begin(), row.end(), 0);
    iota(col.begin(), col.end(), 0);
    string op;
    int x, y;
    while (k--) {
        cin >> op >> x >> y;
        if (op[0] == 'r') swap(row[x], row[y]);
        else if (op[0] == 'g') cout << a[row[x]][col[y]] << '\n';
        else swap(col[x], col[y]);  // 'c' (may be a non-ASCII look-alike)
    }
    return 0;
}
