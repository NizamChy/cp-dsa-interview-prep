/*
 * Problem : Left Max (Sheet 7 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/Z
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Carry the running maximum through the recursion: at index i print max(cur, a[i]), then recurse on i+1.
 * Time    : O(n)
 * Tags    : recursion, prefix-max
 */
#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> a;

void go(int i, long long cur) {
    if (i == n) return;
    cur = max(cur, a[i]);
    cout << cur << ' ';
    go(i + 1, cur);   // depth up to 1e5, fine
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    a.resize(n);
    for (auto &x : a) cin >> x;
    go(0, LLONG_MIN);
    cout << '\n';
}
