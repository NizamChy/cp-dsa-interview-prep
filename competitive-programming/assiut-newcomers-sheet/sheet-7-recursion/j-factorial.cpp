/*
 * Problem : Factorial (Sheet 7 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/J
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : fact(n) = n * fact(n-1), base fact(0) = 1; 20! fits in long long.
 * Time    : O(n)
 * Tags    : recursion, math
 */
#include <bits/stdc++.h>
using namespace std;

long long fact(int n) {
    return n <= 1 ? 1 : n * fact(n - 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    cout << fact(n) << '\n';
}
