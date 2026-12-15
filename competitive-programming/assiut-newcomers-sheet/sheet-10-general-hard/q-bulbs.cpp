/*
 * Problem : Bulbs (Sheet 10 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/Q
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : After moment k exactly k+1 distinct bulbs are on; they are all blue iff they are
 *           bulbs 1..k+1, i.e. iff the maximum turned on so far equals k+1.
 * Time    : O(n)
 * Tags    : arrays, prefix max
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int mx = 0, moments = 0;
    for (int k = 1; k <= n; k++) {
        int x;
        cin >> x;
        mx = max(mx, x);
        if (mx == k) moments++;
    }
    cout << moments << '\n';
    return 0;
}
