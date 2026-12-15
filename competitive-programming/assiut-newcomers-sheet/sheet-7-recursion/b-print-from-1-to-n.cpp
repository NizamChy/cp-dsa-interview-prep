/*
 * Problem : Print from 1 to N (Sheet 7 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/B
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Recurse on n-1 first, then print n, so numbers come out in increasing order.
 * Time    : O(n)
 * Tags    : recursion
 */
#include <bits/stdc++.h>
using namespace std;

void print_up(int n) {
    if (n == 0) return;
    print_up(n - 1);   // print 1..n-1 first
    cout << n << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    print_up(n);
}
