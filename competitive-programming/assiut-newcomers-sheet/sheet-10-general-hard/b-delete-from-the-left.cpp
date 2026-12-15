/*
 * Problem : Delete from the Left (Sheet 10 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/B
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Deleting from the left keeps suffixes, so the best we can keep is the longest
 *           common suffix c. Everything else is deleted: |s| + |t| - 2c.
 * Time    : O(|s| + |t|)
 * Tags    : strings, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;
    int i = s.size() - 1, j = t.size() - 1, common = 0;
    while (i >= 0 && j >= 0 && s[i] == t[j]) { common++; i--; j--; }
    cout << (long long)s.size() + t.size() - 2LL * common << '\n';
    return 0;
}
