/*
 * Problem : Matrix (Sheet 3 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/T
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Primary diagonal is A[i][i], secondary is A[i][n-1-i]; print |sum1 - sum2|.
 * Time    : O(N^2)
 * Tags    : arrays, 2d arrays, matrix
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long p = 0, s = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            if (i == j) p += x;
            if (i + j == n - 1) s += x;
        }
    cout << llabs(p - s) << '\n';
    return 0;
}
