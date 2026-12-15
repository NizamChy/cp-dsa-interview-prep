/*
 * Problem : Max Number (Sheet 7 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/K
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : mx(i) = max(a[i], mx(i+1)), with the last element as the base case.
 * Time    : O(n)
 * Tags    : recursion, arrays
 */
#include <bits/stdc++.h>
using namespace std;

int n;
long long a[1005];

long long mx(int i) {
    if (i == n - 1) return a[i];
    return max(a[i], mx(i + 1));
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << mx(0) << '\n';
}
