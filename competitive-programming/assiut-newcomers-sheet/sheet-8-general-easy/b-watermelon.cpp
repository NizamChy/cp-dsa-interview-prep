/*
 * Problem : Watermelon (Sheet 8 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/B
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Two positive even parts exist iff w is even and w > 2 (2 = 2 + 0 is not allowed).
 * Time    : O(1)
 * Tags    : math, parity
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int w;
    cin >> w;
    cout << (w % 2 == 0 && w > 2 ? "YES" : "NO") << '\n';
    return 0;
}
