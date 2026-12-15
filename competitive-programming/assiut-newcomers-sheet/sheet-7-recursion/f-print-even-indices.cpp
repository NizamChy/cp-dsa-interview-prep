/*
 * Problem : Print Even Indices (Sheet 7 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/F
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Start the recursion at the last even index and step down by 2 until below 0.
 * Time    : O(n)
 * Tags    : recursion, arrays
 */
#include <bits/stdc++.h>
using namespace std;

long long a[1005];

void go(int i) {
    if (i < 0) return;
    cout << a[i] << ' ';
    go(i - 2);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    int last = (n - 1) % 2 == 0 ? n - 1 : n - 2;   // largest even index
    go(last);
    cout << '\n';
}
