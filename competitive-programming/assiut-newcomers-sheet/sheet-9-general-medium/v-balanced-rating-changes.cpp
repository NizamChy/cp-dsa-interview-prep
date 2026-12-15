/*
 * Problem : Balanced Rating Changes (Sheet 9 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/V
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Even values halve exactly. Odd values alternate ceil, floor, ceil, ... - there is an even number of odd values, so the +-1/2 errors cancel.
 * Time    : O(n)
 * Tags    : math, greedy, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    bool up = true;  // next odd value gets rounded up?
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        int fl = (a >= 0) ? a / 2 : -((-a + 1) / 2);  // floor(a/2)
        int b = fl;
        if (a % 2 != 0) {
            if (up) b = fl + 1;
            up = !up;
        }
        cout << b << '\n';
    }
    return 0;
}
