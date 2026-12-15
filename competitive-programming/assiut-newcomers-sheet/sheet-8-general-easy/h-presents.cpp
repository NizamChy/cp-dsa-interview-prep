/*
 * Problem : Presents (Sheet 8 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/H
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Friend i gave to p[i], so the giver of p[i] is i: build the inverse permutation.
 * Time    : O(n)
 * Tags    : implementation, permutations
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> giver(n + 1);
    for (int i = 1; i <= n; i++) {
        int p;
        cin >> p;
        giver[p] = i;
    }
    for (int i = 1; i <= n; i++) cout << giver[i] << " \n"[i == n];
    return 0;
}
