/*
 * Problem : Palindrome Array (Sheet 7 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/R
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Compare a[l] and a[r], then recurse on (l+1, r-1); the depth is n/2 <= 5e4.
 * Time    : O(n)
 * Tags    : recursion, two-pointers
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> a;

bool pal(int l, int r) {
    if (l >= r) return true;
    return a[l] == a[r] && pal(l + 1, r - 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    a.resize(n);
    for (auto &x : a) cin >> x;
    cout << (pal(0, n - 1) ? "YES" : "NO") << '\n';
}
