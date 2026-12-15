/*
 * Problem : Is B a subsequence of A ? (Sheet 3 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/U
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Two pointers: walk through A and advance in B whenever the current elements match.
 * Time    : O(N + M)
 * Tags    : arrays, two pointers, subsequence
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    int j = 0;
    for (int i = 0; i < n && j < m; i++)
        if (a[i] == b[j]) j++;
    cout << (j == m ? "YES" : "NO") << '\n';
    return 0;
}
