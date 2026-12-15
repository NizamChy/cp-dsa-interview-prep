/*
 * Problem : Replace MinMax (Sheet 3 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/M
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Find the positions of the minimum and maximum (values are distinct) and swap those two cells.
 * Time    : O(N)
 * Tags    : arrays, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    int mn = min_element(a.begin(), a.end()) - a.begin();
    int mx = max_element(a.begin(), a.end()) - a.begin();
    swap(a[mn], a[mx]);
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
