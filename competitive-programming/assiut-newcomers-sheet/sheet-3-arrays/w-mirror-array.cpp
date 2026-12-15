/*
 * Problem : Mirror Array (Sheet 3 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/W
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : A mirror flips left and right, so print every row in reverse order.
 * Time    : O(N * M)
 * Tags    : arrays, 2d arrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        vector<long long> row(m);
        for (auto &x : row) cin >> x;
        for (int j = m - 1; j >= 0; j--) cout << row[j] << ' ';
        cout << '\n';
    }
    return 0;
}
