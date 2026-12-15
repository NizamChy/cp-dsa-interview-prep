/*
 * Problem : Smallest Pair (Sheet 3 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/I
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Brute force over all pairs i < j (N <= 100) and keep the minimum of A[i] + A[j] + j - i.
 * Time    : O(T * N^2)
 * Tags    : arrays, brute force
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
        vector<long long> a(n);
        for (auto &x : a) cin >> x;
        long long best = LLONG_MAX;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                best = min(best, a[i] + a[j] + j - i);
        cout << best << '\n';
    }
    return 0;
}
