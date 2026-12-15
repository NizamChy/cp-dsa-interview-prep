/*
 * Problem : Suffix Sum (Sheet 7 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/M
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Sum from the end: f(i, m) = a[i] + f(i-1, m-1) until m hits 0. The depth is at most 1e5, which is fine.
 * Time    : O(M)
 * Tags    : recursion, arrays, prefix-sums
 */
#include <bits/stdc++.h>
using namespace std;

vector<long long> a;

// sum of the m elements ending at index i
long long suf(int i, int m) {
    if (m == 0) return 0;
    return a[i] + suf(i - 1, m - 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, m; cin >> n >> m;
    a.resize(n);
    for (auto &x : a) cin >> x;
    cout << suf(n - 1, m) << '\n';
}
