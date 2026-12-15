/*
 * Problem : Distance points (Sheet 6 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/R
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Euclidean distance sqrt(dx^2 + dy^2); squares reach 10^18 so use long long and long double.
 * Time    : O(1)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    long double dx = x1 - x2, dy = y1 - y2;
    cout << fixed << setprecision(9) << (double)sqrtl(dx * dx + dy * dy) << "\n";
}
