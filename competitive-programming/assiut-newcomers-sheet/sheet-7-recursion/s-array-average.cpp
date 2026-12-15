/*
 * Problem : Array Average (Sheet 7 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/S
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Get the sum recursively in long long, then divide by N and print with 6 decimals.
 * Time    : O(n)
 * Tags    : recursion, arrays
 */
#include <bits/stdc++.h>
using namespace std;

int n;
long long a[105];

long long sum(int i) {
    return i == n ? 0 : a[i] + sum(i + 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << fixed << setprecision(6) << (double)sum(0) / n << '\n';
}
