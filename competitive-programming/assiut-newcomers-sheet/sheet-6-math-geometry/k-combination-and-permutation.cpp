/*
 * Problem : Combination and Permutation (Sheet 6 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/K
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : nPr = A*(A-1)*...*(A-B+1); nCr built incrementally as C = C*(A-i)/(i+1), which stays exact. 19! fits in long long.
 * Time    : O(b)
 * Tags    : math, combinatorics
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b;
    cin >> a >> b;
    ll npr = 1, ncr = 1;
    for (ll i = 0; i < b; i++) {
        npr *= (a - i);
        ncr = ncr * (a - i) / (i + 1);  // always an integer: C(a, i+1)
    }
    cout << ncr << " " << npr << "\n";
}
