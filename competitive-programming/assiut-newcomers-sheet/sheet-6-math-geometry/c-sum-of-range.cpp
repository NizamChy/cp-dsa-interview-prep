/*
 * Problem : Sum of Range (Sheet 6 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/C
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Order A <= B, use the arithmetic-series formula for the total; evens are 2 * (sum of k for k in [ceil(A/2), B/2]); odds = total - evens.
 * Time    : O(1)
 * Tags    : math, arithmetic series
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// sum of integers in [l, r] (0 if empty)
ll rangeSum(ll l, ll r) {
    if (l > r) return 0;
    return (l + r) * (r - l + 1) / 2;
}

int main() {
    ll a, b;
    cin >> a >> b;
    if (a > b) swap(a, b);
    ll total = rangeSum(a, b);
    ll even = 2 * rangeSum((a + 1) / 2, b / 2);
    cout << total << "\n" << even << "\n" << total - even << "\n";
}
