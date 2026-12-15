/*
 * Problem : Summation (Sheet 7 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/L
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : sum(i) = a[i] + sum(i+1); use long long because the total can reach 1e12.
 * Time    : O(n)
 * Tags    : recursion, arrays
 */
#include <bits/stdc++.h>
using namespace std;

int n;
long long a[1005];

long long sum(int i) {
    if (i == n) return 0;
    return a[i] + sum(i + 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << sum(0) << '\n';
}
