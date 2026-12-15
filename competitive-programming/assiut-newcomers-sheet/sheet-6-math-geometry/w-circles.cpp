/*
 * Problem : Circles (Sheet 6 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/W
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Center = midpoint, radius = half the diameter. Work with doubled coordinates to stay integral; circles meet iff d <= r1 + r2, checked exactly by squaring.
 * Time    : O(1)
 * Tags    : geometry, circles
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

int main() {
    ll x1, y1, x2, y2, x3, y3, x4, y4;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
    // everything doubled: centers 2C, radii 2r
    ll a = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);  // (2r1)^2
    ll b = (x3 - x4) * (x3 - x4) + (y3 - y4) * (y3 - y4);  // (2r2)^2
    ll cx = (x1 + x2) - (x3 + x4), cy = (y1 + y2) - (y3 + y4);
    ll c = cx * cx + cy * cy;                              // (2d)^2
    // d <= r1 + r2  <=>  c <= a + b + 2*sqrt(a*b)
    i128 t = (i128)c - a - b;
    bool meet = (t <= 0) || (t * t <= (i128)4 * a * b);
    cout << (meet ? "YES" : "NO") << "\n";
}
