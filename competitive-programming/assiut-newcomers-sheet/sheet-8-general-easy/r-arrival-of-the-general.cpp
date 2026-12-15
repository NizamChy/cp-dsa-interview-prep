/*
 * Problem : Arrival of the General (Sheet 8 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/R
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Bubble the leftmost maximum to the front and the rightmost minimum to the back.
 *           If the max starts right of the min, moving one passes over the other, saving one swap.
 * Time    : O(n)
 * Tags    : greedy, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    int iMax = 0, iMin = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > a[iMax]) iMax = i;   // leftmost maximum
        if (a[i] <= a[iMin]) iMin = i;  // rightmost minimum
    }
    int ans = iMax + (n - 1 - iMin);
    if (iMax > iMin) ans--;
    cout << ans << '\n';
    return 0;
}
