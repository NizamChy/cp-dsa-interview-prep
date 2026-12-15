/*
 * Problem : Pyramid (Sheet 7 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/G
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Row i (1-based) has N-i leading spaces and 2i-1 stars; recursion prints rows 1..i-1 before row i.
 * Time    : O(N^2)
 * Tags    : recursion, patterns
 */
#include <bits/stdc++.h>
using namespace std;

int n;

void row(int i) {
    if (i == 0) return;
    row(i - 1);   // rows above first
    cout << string(n - i, ' ') << string(2 * i - 1, '*') << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    row(n);
}
