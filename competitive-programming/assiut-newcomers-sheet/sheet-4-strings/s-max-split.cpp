/*
 * Problem : Max Split (Sheet 4 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/S
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Keep a running balance (+1 for L, -1 for R); every time it returns to 0 cut a piece there.
 * Time    : O(|S|)
 * Tags    : strings, greedy
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    vector<string> parts;
    int bal = 0;
    string cur;
    for (char c : s) {
        cur += c;
        bal += (c == 'L' ? 1 : -1);
        if (bal == 0) {
            parts.push_back(cur);
            cur.clear();
        }
    }
    cout << parts.size() << '\n';
    for (auto &p : parts) cout << p << '\n';
    return 0;
}
