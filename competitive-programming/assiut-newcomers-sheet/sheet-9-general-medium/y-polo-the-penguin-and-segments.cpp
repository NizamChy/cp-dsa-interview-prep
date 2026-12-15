/*
 * Problem : Polo the Penguin and Segments (Sheet 9 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/Y
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Segments are disjoint, so the value is the sum of lengths S; each move adds exactly 1, answer is (k - S mod k) mod k.
 * Time    : O(n)
 * Tags    : math, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    cin >> n >> k;
    long long S = 0;
    for (int i = 0; i < n; i++) {
        long long l, r;
        cin >> l >> r;
        S += r - l + 1;
    }
    cout << (k - S % k) % k << '\n';
    return 0;
}
