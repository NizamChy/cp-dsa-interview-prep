/*
 * Problem : Night at the Museum (Sheet 8 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/Q
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : The 26 letters sit on a circle; moving between letters costs min(d, 26 - d) where d is
 *           their alphabet distance. Sum this from 'a' through every letter of the name.
 * Time    : O(|s|)
 * Tags    : implementation, strings, circular distance
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    char cur = 'a';
    int total = 0;
    for (char c : s) {
        int d = abs(c - cur);
        total += min(d, 26 - d);
        cur = c;
    }
    cout << total << '\n';
    return 0;
}
