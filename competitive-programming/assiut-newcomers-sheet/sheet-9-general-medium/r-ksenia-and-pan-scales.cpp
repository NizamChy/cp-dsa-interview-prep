/*
 * Problem : Ksenia and Pan Scales (Sheet 9 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/R
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : First fill the lighter pan up to the heavier one, then split the rest evenly; impossible if not enough weights or an odd remainder.
 * Time    : O(len)
 * Tags    : greedy, implementation, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string sc, rest;
    cin >> sc >> rest;
    size_t bar = sc.find('|');
    string L = sc.substr(0, bar), R = sc.substr(bar + 1);
    for (char c : rest) {
        if (L.size() <= R.size()) L += c;  // always feed the lighter pan
        else R += c;
    }
    if (L.size() != R.size()) cout << "Impossible\n";
    else cout << L << '|' << R << '\n';
    return 0;
}
