/*
 * Problem : Max Subarray (Sheet 3 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/L
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : For each length, slide over every start and take the max of that block; any order is accepted.
 * Time    : O(T * N^3)
 * Tags    : arrays, brute force, subarrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto &x : a) cin >> x;
        for (int len = 1; len <= n; len++)
            for (int i = 0; i + len <= n; i++)
                cout << *max_element(a.begin() + i, a.begin() + i + len) << ' ';
        cout << '\n';
    }
    return 0;
}
