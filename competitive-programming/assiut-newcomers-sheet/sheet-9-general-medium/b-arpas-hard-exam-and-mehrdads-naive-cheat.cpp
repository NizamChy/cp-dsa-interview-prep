/*
 * Problem : Arpa's hard exam and Mehrdad's naive cheat (Sheet 9 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/B
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Last digit of 8^n cycles 8,4,2,6 for n>=1; n=0 gives 1.
 * Time    : O(1)
 * Tags    : math, number theory
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    if (n == 0) { cout << 1 << '\n'; return 0; }
    int cyc[4] = {6, 8, 4, 2};  // index n % 4
    cout << cyc[n % 4] << '\n';
    return 0;
}
