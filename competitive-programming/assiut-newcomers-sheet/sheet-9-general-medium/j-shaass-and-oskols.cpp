/*
 * Problem : Shaass and Oskols (Sheet 9 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/J
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Simulate: shooting bird y on wire x sends y-1 birds up and a[x]-y birds down (if those wires exist), wire x empties.
 * Time    : O(n + m)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    int m;
    cin >> m;
    while (m--) {
        int x, y;
        cin >> x >> y;
        // a[0] and a[n+1] are sentinels for birds that fly away
        a[x - 1] += y - 1;
        a[x + 1] += a[x] - y;
        a[x] = 0;
    }
    for (int i = 1; i <= n; i++) cout << a[i] << '\n';
    return 0;
}
