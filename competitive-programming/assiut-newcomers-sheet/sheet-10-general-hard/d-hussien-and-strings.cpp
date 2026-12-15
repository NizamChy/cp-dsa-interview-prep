/*
 * Problem : Hussien and Strings (Sheet 10 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/D
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Exactly one swap. If A == B we need two equal letters to swap harmlessly; otherwise
 *           A and B must differ in exactly two positions i, j with A[i] = B[j] and A[j] = B[i].
 * Time    : O(n)
 * Tags    : strings, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    cin >> a >> b;
    bool ok = false;
    if (a.size() == b.size()) {
        vector<int> diff;
        for (int i = 0; i < (int)a.size(); i++)
            if (a[i] != b[i]) diff.push_back(i);
        if (diff.empty()) {
            // swapping two equal letters leaves A unchanged
            int cnt[26] = {0};
            for (char c : a)
                if (++cnt[c - 'a'] >= 2) ok = true;
        } else if (diff.size() == 2) {
            int i = diff[0], j = diff[1];
            ok = (a[i] == b[j] && a[j] == b[i]);
        }
    }
    cout << (ok ? "YES" : "NO") << '\n';
    return 0;
}
