/*
 * Problem : Twins (Sheet 9 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/G
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Take the largest coins first until my sum is strictly more than half of the total.
 * Time    : O(n log n)
 * Tags    : greedy, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    int total = 0;
    for (auto &x : a) { cin >> x; total += x; }
    sort(a.rbegin(), a.rend());
    int mine = 0, cnt = 0;
    while (mine <= total - mine) mine += a[cnt++];
    cout << cnt << '\n';
    return 0;
}
