/*
 * Problem : New Password (Sheet 10 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/V
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Cycle through the first k letters: abc..abc... Since k >= 2 and n >= k, neighbours
 *           always differ and exactly k distinct letters appear.
 * Time    : O(n)
 * Tags    : constructive, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    string res;
    for (int i = 0; i < n; i++) res += char('a' + i % k);
    cout << res << '\n';
    return 0;
}
