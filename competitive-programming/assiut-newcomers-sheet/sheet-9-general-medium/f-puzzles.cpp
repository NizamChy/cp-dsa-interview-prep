/*
 * Problem : Puzzles (Sheet 9 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/F
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Sort; the best n puzzles are consecutive in sorted order, so check every window of size n.
 * Time    : O(m log m)
 * Tags    : greedy, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> f(m);
    for (auto &x : f) cin >> x;
    sort(f.begin(), f.end());
    int best = INT_MAX;
    for (int i = 0; i + n <= m; i++) best = min(best, f[i + n - 1] - f[i]);
    cout << best << '\n';
    return 0;
}
