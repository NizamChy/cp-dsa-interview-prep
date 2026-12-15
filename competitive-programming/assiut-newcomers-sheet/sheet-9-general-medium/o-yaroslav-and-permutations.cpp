/*
 * Problem : Yaroslav and Permutations (Sheet 9 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/O
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Possible iff the most frequent value appears at most ceil(n/2) times.
 * Time    : O(n)
 * Tags    : greedy, counting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> cnt(1001, 0);
    int mx = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        mx = max(mx, ++cnt[x]);
    }
    cout << (mx <= (n + 1) / 2 ? "YES" : "NO") << '\n';
    return 0;
}
