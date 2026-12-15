/*
 * Problem : Straight Line (Sheet 6 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/U
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Three points are collinear iff the cross product (P2 - P1) x (P3 - P1) is zero.
 * Time    : O(1)
 * Tags    : geometry, cross product
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    ll cross = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
    cout << (cross == 0 ? "YES" : "NO") << "\n";
}
