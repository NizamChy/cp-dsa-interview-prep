/*
 * Problem : Cakeminator (Sheet 8 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/N
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Eat every strawberry-free row and column. With R free rows and C free columns the
 *           eaten cells are R*c + C*r - R*C (cells at both a free row and column counted once).
 * Time    : O(r * c)
 * Tags    : implementation, counting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int r, c;
    cin >> r >> c;
    vector<string> g(r);
    for (auto &row : g) cin >> row;

    vector<bool> badRow(r, false), badCol(c, false);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            if (g[i][j] == 'S') badRow[i] = badCol[j] = true;

    int freeRows = count(badRow.begin(), badRow.end(), false);
    int freeCols = count(badCol.begin(), badCol.end(), false);
    cout << freeRows * c + freeCols * r - freeRows * freeCols << '\n';
    return 0;
}
