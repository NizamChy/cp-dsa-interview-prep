/*
 * Problem : 3n + 1 sequence (Sheet 7 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/Q
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : len(1) = 1, otherwise 1 + len(next term). Use long long because intermediate terms exceed int range.
 * Time    : O(length of the sequence), a few hundred steps for n <= 1e5
 * Tags    : recursion, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int len(long long n) {
    if (n == 1) return 1;
    return 1 + len(n % 2 ? 3 * n + 1 : n / 2);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n; cin >> n;
    cout << len(n) << '\n';
}
