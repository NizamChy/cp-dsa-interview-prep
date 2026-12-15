/*
 * Problem : Sum of a Matrix (Sheet 7 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/N
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Recurse cell by cell in row-major order (r, c) -> (r, c+1) or the next row, printing A+B.
 * Time    : O(R*C)
 * Tags    : recursion, matrices
 */
#include <bits/stdc++.h>
using namespace std;

int R, C, A[105][105], B[105][105];

void print_cell(int r, int c) {
    if (r == R) return;
    if (c == C) { cout << '\n'; print_cell(r + 1, 0); return; }
    if (c) cout << ' ';
    cout << A[r][c] + B[r][c];
    print_cell(r, c + 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> R >> C;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) cin >> A[i][j];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) cin >> B[i][j];
    print_cell(0, 0);   // max depth R*C + R ~ 1e4, fine
}
