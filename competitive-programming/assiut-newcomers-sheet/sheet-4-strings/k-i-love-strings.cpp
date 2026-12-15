/*
 * Problem : I Love strings (Sheet 4 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/K
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Alternate one character from S and one from T, then append the leftover tail of the longer one.
 * Time    : O(N * (|S| + |T|))
 * Tags    : strings, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        string s, t, res;
        cin >> s >> t;
        size_t i = 0;
        for (; i < s.size() && i < t.size(); i++) {
            res += s[i];
            res += t[i];
        }
        res += s.substr(min(i, s.size()));
        res += t.substr(min(i, t.size()));
        cout << res << '\n';
    }
    return 0;
}
