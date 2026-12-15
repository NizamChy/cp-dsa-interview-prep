/*
 * Problem : Swapping With Matrix (Sheet 5 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/I
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : One function swaps rows X and Y, another swaps columns X and Y, then print the matrix.
 * Time    : O(N^2)
 * Tags    : functions, 2d arrays, matrix
 */
#include <bits/stdc++.h>
using namespace std;

void swapRows(vector<vector<int>> &a, int x, int y) {
    swap(a[x], a[y]);
}

void swapCols(vector<vector<int>> &a, int x, int y) {
    for (auto &row : a) swap(row[x], row[y]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x, y;
    cin >> n >> x >> y;
    vector<vector<int>> a(n, vector<int>(n));
    for (auto &row : a)
        for (auto &v : row) cin >> v;
    swapRows(a, x - 1, y - 1);
    swapCols(a, x - 1, y - 1);
    for (auto &row : a) {
        for (int v : row) cout << v << ' ';
        cout << '\n';
    }
    return 0;
}
