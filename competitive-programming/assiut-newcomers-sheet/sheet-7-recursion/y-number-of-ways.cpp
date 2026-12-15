/*
 * Problem : Number of Ways (Sheet 7 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/Y
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : ways(s) = ways(s+1) + ways(s+2) + ways(s+3), with ways(E) = 1 and 0 past E.
 * Time    : O(3^(E-S)), small for E - S <= 14
 * Tags    : recursion, counting
 */
#include <bits/stdc++.h>
using namespace std;

int E;

long long ways(int s) {
    if (s == E) return 1;
    if (s > E) return 0;
    return ways(s + 1) + ways(s + 2) + ways(s + 3);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int S; cin >> S >> E;
    cout << ways(S) << '\n';
}
