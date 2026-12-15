/*
 * Problem : Print from N to 1 (Sheet 7 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/C
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Print n, then recurse on n-1; a space goes before every number except N.
 * Time    : O(n)
 * Tags    : recursion
 */
#include <bits/stdc++.h>
using namespace std;

void print_down(int n, int top) {
    if (n == 0) return;
    if (n != top) cout << ' ';
    cout << n;
    print_down(n - 1, top);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    print_down(n, n);
    cout << '\n';
}
