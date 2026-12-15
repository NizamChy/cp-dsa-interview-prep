/*
 * Problem : Numbers Histogram (Sheet 2 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/N
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : For every number X print the symbol X times on its own line.
 * Time    : O(sum of X)
 * Tags    : loops, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char s;
    int n;
    cin >> s >> n;
    while (n--) {
        int x;
        cin >> x;
        cout << string(x, s) << '\n';
    }
    return 0;
}
