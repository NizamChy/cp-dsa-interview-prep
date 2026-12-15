/*
 * Problem : Fox And Snake (Sheet 8 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/F
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Even rows (0-based) are full of '#'. Odd rows have one '#': at the right end for
 *           rows 1, 5, 9, ... and at the left end for rows 3, 7, 11, ...
 * Time    : O(n * m)
 * Tags    : implementation, patterns
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        string row(m, '.');
        if (i % 2 == 0) row = string(m, '#');
        else if (i % 4 == 1) row[m - 1] = '#';
        else row[0] = '#';
        cout << row << '\n';
    }
    return 0;
}
