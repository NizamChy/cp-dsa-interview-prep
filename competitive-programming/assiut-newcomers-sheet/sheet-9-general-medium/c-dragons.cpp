/*
 * Problem : Dragons (Sheet 9 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/C
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Fight dragons from weakest to strongest; if the weakest remaining one can't be beaten, nothing can.
 * Time    : O(n log n)
 * Tags    : greedy, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long s;
    int n;
    cin >> s >> n;
    vector<pair<int, int>> d(n);
    for (auto &p : d) cin >> p.first >> p.second;
    sort(d.begin(), d.end());
    for (auto &p : d) {
        if (s <= p.first) { cout << "NO\n"; return 0; }
        s += p.second;
    }
    cout << "YES\n";
    return 0;
}
