/*
 * Problem : No Time for Dragons (Sheet 10 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/P
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Fight dragons in decreasing order of survivors a - b (exchange argument). The army
 *           needed is max over i of (soldiers lost before i) + a_i.
 * Time    : O(n log n)
 * Tags    : greedy, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, long long>> d(n);
    for (auto &[a, b] : d) cin >> a >> b;
    sort(d.begin(), d.end(), [](const auto &x, const auto &y) {
        return x.first - x.second > y.first - y.second;
    });

    long long lost = 0, need = 0;
    for (auto &[a, b] : d) {
        need = max(need, lost + a);
        lost += b;
    }
    cout << need << '\n';
    return 0;
}
