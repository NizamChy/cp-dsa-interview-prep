/*
 * Problem : Spiral (Sheet 10 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/Y
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Keep four borders (top, bottom, left, right). Walk the top row, right column,
 *           bottom row (reversed), left column (upwards), shrink the borders and repeat.
 * Time    : O(n * m)
 * Tags    : matrices, implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<long long>> a(n, vector<long long>(m));
    for (auto &row : a)
        for (auto &v : row) cin >> v;

    string out;
    out.reserve((size_t)n * m * 4);
    auto emit = [&](long long v) { out += to_string(v); out += ' '; };

    int top = 0, bottom = n - 1, left = 0, right = m - 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) emit(a[top][j]);
        for (int i = top + 1; i <= bottom; i++) emit(a[i][right]);
        if (top < bottom)  // bottom row only if it is a different row
            for (int j = right - 1; j >= left; j--) emit(a[bottom][j]);
        if (left < right)  // left column only if it is a different column
            for (int i = bottom - 1; i > top; i--) emit(a[i][left]);
        top++; bottom--; left++; right--;
    }
    out += '\n';
    cout << out;
    return 0;
}
