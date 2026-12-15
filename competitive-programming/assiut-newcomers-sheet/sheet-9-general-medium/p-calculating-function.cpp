/*
 * Problem : Calculating Function (Sheet 9 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/P
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Pair terms (-1+2), (-3+4)...: each pair gives +1. Even n -> n/2, odd n -> n/2 - n = -(n+1)/2.
 * Time    : O(1)
 * Tags    : math
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    cout << (n % 2 == 0 ? n / 2 : -(n + 1) / 2) << '\n';
    return 0;
}
