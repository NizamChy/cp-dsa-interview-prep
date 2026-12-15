/*
 * Problem : Binary Search (Sheet 3 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/Z
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Sort the array once, then answer each query with binary search.
 * Time    : O((N + Q) log N)
 * Tags    : arrays, sorting, binary search
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    while (q--) {
        int x;
        cin >> x;
        cout << (binary_search(a.begin(), a.end(), x) ? "found" : "not found") << '\n';
    }
    return 0;
}
