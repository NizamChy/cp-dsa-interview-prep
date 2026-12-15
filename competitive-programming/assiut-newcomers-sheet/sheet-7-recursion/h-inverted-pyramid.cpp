/*
 * Problem : Inverted Pyramid (Sheet 7 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/H
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Print the widest row first, then recurse on smaller rows; row i has N-i spaces and 2i-1 stars.
 * Time    : O(N^2)
 * Tags    : recursion, patterns
 */
#include <bits/stdc++.h>
using namespace std;

int n;

void row(int i) {
    if (i == 0) return;
    cout << string(n - i, ' ') << string(2 * i - 1, '*') << '\n';
    row(i - 1);   // narrower rows below
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    row(n);
}
