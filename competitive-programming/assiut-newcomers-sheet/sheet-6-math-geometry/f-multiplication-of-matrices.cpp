/*
 * Problem : Multiplication of Matrices (Sheet 6 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/F
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Standard triple loop: C[i][j] = sum over k of A[i][k] * B[k][j].
 * Time    : O(RA * CA * CB)
 * Tags    : math, matrices, implementation
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int ra, ca;
    cin >> ra >> ca;
    vector<vector<ll>> a(ra, vector<ll>(ca));
    for (auto &row : a) for (auto &x : row) cin >> x;
    int rb, cb;
    cin >> rb >> cb;
    vector<vector<ll>> b(rb, vector<ll>(cb));
    for (auto &row : b) for (auto &x : row) cin >> x;

    for (int i = 0; i < ra; i++) {
        for (int j = 0; j < cb; j++) {
            ll s = 0;
            for (int k = 0; k < ca; k++) s += a[i][k] * b[k][j];
            cout << s << (j + 1 < cb ? ' ' : '\n');
        }
    }
}
