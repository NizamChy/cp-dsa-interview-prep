/*
 * Problem : Strange Addition (Sheet 10 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/X
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Numbers are 0..100. 0 and 100 fit with anything; at most one number may use the
 *           units digit and at most one the tens digit. Take 0, 100, one of 1..9, one of
 *           10,20..90, and only if both of the last two are missing, one "two-digit" number like 37.
 * Time    : O(k)
 * Tags    : greedy, constructive, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;
    int zero = -1, hundred = -1, units = -1, tens = -1, both = -1;
    for (int i = 0; i < k; i++) {
        int d;
        cin >> d;
        if (d == 0) zero = d;
        else if (d == 100) hundred = d;
        else if (d < 10) { if (units == -1) units = d; }
        else if (d % 10 == 0) { if (tens == -1) tens = d; }
        else if (both == -1) both = d;
    }

    vector<int> chosen;
    if (zero != -1) chosen.push_back(zero);
    if (hundred != -1) chosen.push_back(hundred);
    if (units != -1) chosen.push_back(units);
    if (tens != -1) chosen.push_back(tens);
    if (units == -1 && tens == -1 && both != -1) chosen.push_back(both);
    sort(chosen.begin(), chosen.end());

    cout << chosen.size() << '\n';
    for (int v : chosen) cout << v << ' ';
    cout << '\n';
    return 0;
}
