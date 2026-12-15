/*
 * Problem : Replace Word (Sheet 4 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/V
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Scan left to right; whenever "EGYPT" starts here emit a space and jump 5, otherwise copy the char.
 * Time    : O(|S|)
 * Tags    : strings, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, res;
    cin >> s;
    for (size_t i = 0; i < s.size();) {
        if (s.compare(i, 5, "EGYPT") == 0) {
            res += ' ';
            i += 5;
        } else {
            res += s[i++];
        }
    }
    cout << res << '\n';
    return 0;
}
