/*
 * Problem : Katryoshka (Sheet 10 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/N
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Way 2 is never better than way 3 (it only costs an extra eye). Way 3 uses fewer eyes
 *           than way 1, so build x = min(n, m, k) of way 3 first, then min((n-x)/2, k-x) of way 1.
 * Time    : O(1)
 * Tags    : greedy, math
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m, k;
    cin >> n >> m >> k;
    long long x = min({n, m, k});
    long long y = min((n - x) / 2, k - x);
    cout << x + y << '\n';
    return 0;
}
