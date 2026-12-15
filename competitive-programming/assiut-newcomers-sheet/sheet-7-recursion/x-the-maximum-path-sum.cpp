/*
 * Problem : The maximum path-sum (Sheet 7 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/X
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : best(i,j) = a[i][j] + max(best going down, best going right), base case at (N,M); memoized.
 * Time    : O(N*M)
 * Tags    : recursion, dp, grid
 */
#include <bits/stdc++.h>
using namespace std;

int n, m;
long long a[12][12], memo[12][12];
bool seen[12][12];

long long best(int i, int j) {
    if (i == n - 1 && j == m - 1) return a[i][j];
    if (seen[i][j]) return memo[i][j];
    seen[i][j] = true;
    long long r = LLONG_MIN;
    if (i + 1 < n) r = max(r, best(i + 1, j));
    if (j + 1 < m) r = max(r, best(i, j + 1));
    return memo[i][j] = a[i][j] + r;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> a[i][j];
    cout << best(0, 0) << '\n';
}
