/*
 * Problem : Two Lines (Sheet 6 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/V
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Two lines are parallel iff the cross product of their direction vectors is zero (exact integers).
 * Time    : O(1)
 * Tags    : geometry, cross product
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll x1, y1, x2, y2, x3, y3, x4, y4;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
    ll cross = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
    cout << (cross == 0 ? "YES" : "NO") << "\n";
}
