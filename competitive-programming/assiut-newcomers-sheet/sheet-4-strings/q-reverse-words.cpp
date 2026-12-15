/*
 * Problem : Reverse Words (Sheet 4 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/Q
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Read the whole line and reverse every maximal run of non-space characters in place; spaces stay put.
 * Time    : O(|S|)
 * Tags    : strings, two pointers
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    getline(cin, s);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    size_t i = 0;
    while (i < s.size()) {
        if (s[i] == ' ') { i++; continue; }
        size_t j = i;
        while (j < s.size() && s[j] != ' ') j++;
        reverse(s.begin() + i, s.begin() + j);
        i = j;
    }
    cout << s << '\n';
    return 0;
}
