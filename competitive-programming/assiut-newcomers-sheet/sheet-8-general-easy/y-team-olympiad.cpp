/*
 * Problem : Team Olympiad (Sheet 8 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/Y
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Bucket children by subject; the number of teams is the smallest bucket size, and
 *           team i takes the i-th child from each bucket.
 * Time    : O(n)
 * Tags    : greedy, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> bucket[4];
    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;
        bucket[t].push_back(i);
    }
    size_t w = min({bucket[1].size(), bucket[2].size(), bucket[3].size()});
    cout << w << '\n';
    for (size_t i = 0; i < w; i++)
        cout << bucket[1][i] << ' ' << bucket[2][i] << ' ' << bucket[3][i] << '\n';
    return 0;
}
