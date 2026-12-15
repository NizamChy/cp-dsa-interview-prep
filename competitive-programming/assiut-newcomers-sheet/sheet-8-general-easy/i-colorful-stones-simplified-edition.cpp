/*
 * Problem : Colorful Stones (Simplified Edition) (Sheet 8 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/I
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Keep Liss's index; for each instruction move forward when it matches the current stone.
 * Time    : O(|t|)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    int pos = 0;
    for (char c : t)
        if (s[pos] == c) pos++;
    cout << pos + 1 << '\n';
    return 0;
}
