/*
 * Problem : Log2 (Sheet 7 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/P
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : floor(log2 n) = 1 + floor(log2(n/2)) for n > 1, with 0 for n = 1.
 * Time    : O(log n)
 * Tags    : recursion, math
 */
#include <bits/stdc++.h>
using namespace std;

int lg(long long n) {
    return n == 1 ? 0 : 1 + lg(n / 2);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n; cin >> n;
    cout << lg(n) << '\n';
}
