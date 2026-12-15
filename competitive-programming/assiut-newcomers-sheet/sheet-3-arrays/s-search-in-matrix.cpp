/*
 * Problem : Search In Matrix (Sheet 3 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/S
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Read the whole grid, then scan it for X (note the reversed wording of the two answers).
 * Time    : O(N * M)
 * Tags    : arrays, 2d arrays, searching
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n * m);
    for (auto &v : a) cin >> v;
    int x;
    cin >> x;
    bool found = find(a.begin(), a.end(), x) != a.end();
    cout << (found ? "will not take number" : "will take number") << '\n';
    return 0;
}
