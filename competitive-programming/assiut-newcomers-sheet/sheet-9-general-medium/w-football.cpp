/*
 * Problem : Football (Sheet 9 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/W
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Count goals per team name with a map and print the team with the most goals.
 * Time    : O(n log n)
 * Tags    : implementation, strings, map
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> goals;
    string s;
    for (int i = 0; i < n; i++) { cin >> s; goals[s]++; }
    string best;
    int mx = -1;
    for (auto &[name, g] : goals)
        if (g > mx) { mx = g; best = name; }
    cout << best << '\n';
    return 0;
}
