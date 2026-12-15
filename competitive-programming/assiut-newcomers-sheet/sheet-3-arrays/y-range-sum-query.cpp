/*
 * Problem : Range sum query (Sheet 3 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/Y
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Prefix sums: sum(L..R) = pre[R] - pre[L-1]; long long since sums reach 1e14.
 * Time    : O(N + Q)
 * Tags    : arrays, prefix sum
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        pre[i] = pre[i - 1] + x;
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << pre[r] - pre[l - 1] << '\n';
    }
    return 0;
}
