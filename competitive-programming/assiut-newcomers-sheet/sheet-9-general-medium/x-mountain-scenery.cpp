/*
 * Problem : Mountain Scenery (Sheet 9 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/X
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Lower any k peaks that stay strictly higher than both neighbours after subtracting 1.
 * Time    : O(n)
 * Tags    : greedy, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> r(2 * n + 2);
    for (int i = 1; i <= 2 * n + 1; i++) cin >> r[i];
    for (int i = 2; i <= 2 * n && k > 0; i += 2)
        if (r[i] - 1 > r[i - 1] && r[i] - 1 > r[i + 1]) { r[i]--; k--; }
    for (int i = 1; i <= 2 * n + 1; i++) cout << r[i] << ' ';
    cout << '\n';
    return 0;
}
