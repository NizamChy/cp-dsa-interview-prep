/*
 * Problem : Mahmoud and a Triangle (Sheet 9 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/S
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : After sorting, if any triple works then some three consecutive values work, so check a[i]+a[i+1] > a[i+2].
 * Time    : O(n log n)
 * Tags    : greedy, sorting, geometry
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    for (int i = 0; i + 2 < n; i++)
        if (a[i] + a[i + 1] > a[i + 2]) { cout << "YES\n"; return 0; }
    cout << "NO\n";
    return 0;
}
