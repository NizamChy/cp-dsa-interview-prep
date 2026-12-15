/*
 * Problem : Dreamoon and Stairs (Sheet 9 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/Q
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Any move count between ceil(n/2) and n is achievable; output the first multiple of m in that range, else -1.
 * Time    : O(1)
 * Tags    : math, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    int lo = (n + 1) / 2;
    int ans = (lo + m - 1) / m * m;  // smallest multiple of m >= lo
    cout << (ans <= n ? ans : -1) << '\n';
    return 0;
}
