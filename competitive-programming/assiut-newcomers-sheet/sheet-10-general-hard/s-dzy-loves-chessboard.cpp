/*
 * Problem : DZY Loves Chessboard (Sheet 10 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/S
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Color like a real chessboard: (i + j) even -> 'B', odd -> 'W'. Adjacent cells always
 *           have different parity; bad cells stay '-'.
 * Time    : O(n * m)
 * Tags    : implementation, constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j < m; j++)
            if (row[j] == '.') row[j] = ((i + j) % 2 == 0) ? 'B' : 'W';
        cout << row << '\n';
    }
    return 0;
}
