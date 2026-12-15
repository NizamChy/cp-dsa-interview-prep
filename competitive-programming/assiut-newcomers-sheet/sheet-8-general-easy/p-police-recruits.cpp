/*
 * Problem : Police Recruits (Sheet 8 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/P
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Track free officers: hiring adds to the pool, a crime uses one officer if any,
 *           otherwise it goes untreated.
 * Time    : O(n)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int freeOfficers = 0, untreated = 0;
    for (int i = 0; i < n; i++) {
        int e;
        cin >> e;
        if (e > 0) freeOfficers += e;
        else if (freeOfficers > 0) freeOfficers--;
        else untreated++;
    }
    cout << untreated << '\n';
    return 0;
}
