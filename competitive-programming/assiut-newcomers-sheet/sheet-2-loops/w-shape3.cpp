/*
 * Problem : Shape3 (Sheet 2 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/W
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Row i (1..N) has N-i spaces then 2i-1 stars; the bottom half repeats the rows in reverse.
 * Time    : O(N^2)
 * Tags    : loops, patterns
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cout << string(n - i, ' ') << string(2 * i - 1, '*') << '\n';
    for (int i = n; i >= 1; i--) cout << string(n - i, ' ') << string(2 * i - 1, '*') << '\n';
    return 0;
}
