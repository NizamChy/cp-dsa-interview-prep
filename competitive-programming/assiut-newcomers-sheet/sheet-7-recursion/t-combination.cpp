/*
 * Problem : Combination (Sheet 7 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/T
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Pascal's rule C(n,r) = C(n-1,r-1) + C(n-1,r) with memoization; C(n,r) = 0 when r > n.
 * Time    : O(N*R)
 * Tags    : recursion, memoization, combinatorics
 */
#include <bits/stdc++.h>
using namespace std;

long long memo[31][31];
bool seen[31][31];

long long C(int n, int r) {
    if (r > n) return 0;
    if (r == 0 || r == n) return 1;
    if (seen[n][r]) return memo[n][r];
    seen[n][r] = true;
    return memo[n][r] = C(n - 1, r - 1) + C(n - 1, r);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, r; cin >> n >> r;
    cout << C(n, r) << '\n';
}
