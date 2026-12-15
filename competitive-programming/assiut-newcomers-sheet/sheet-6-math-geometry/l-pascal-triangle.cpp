/*
 * Problem : Pascal Triangle (Sheet 6 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/L
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Each row starts and ends with 1; inner value = sum of the two values above it.
 * Time    : O(n^2)
 * Tags    : math, combinatorics, implementation
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<ll> row;
    for (int i = 0; i < n; i++) {
        // update in place from the right so we reuse the previous row
        row.push_back(1);
        for (int j = i - 1; j > 0; j--) row[j] += row[j - 1];
        for (ll v : row) cout << v << " ";
        cout << "\n";
    }
}
