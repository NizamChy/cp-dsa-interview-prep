/*
 * Problem : Creating Expression1 (Sheet 7 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/V
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : A[1] always keeps a plus sign; recursively try + and - for each next element and check whether the total hits X.
 * Time    : O(2^(N-1))
 * Tags    : recursion, backtracking, brute-force
 */
#include <bits/stdc++.h>
using namespace std;

int n;
long long X, a[25];

bool can(int i, long long cur) {
    if (i == n) return cur == X;
    return can(i + 1, cur + a[i]) || can(i + 1, cur - a[i]);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> X;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << (can(1, a[0]) ? "YES" : "NO") << '\n';
}
