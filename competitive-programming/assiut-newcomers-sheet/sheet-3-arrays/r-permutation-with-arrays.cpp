/*
 * Problem : Permutation with arrays (Sheet 3 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/R
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : B is a permutation of A exactly when both arrays are equal after sorting.
 * Time    : O(N log N)
 * Tags    : arrays, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    cout << (a == b ? "yes" : "no") << '\n';
    return 0;
}
