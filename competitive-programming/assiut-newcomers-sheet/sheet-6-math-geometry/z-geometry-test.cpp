/*
 * Problem : Geometry Test (Sheet 6 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/Z
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Square fits in the circle iff its diagonal S*sqrt(2) <= 2R, i.e. S^2 <= 2R^2; circle fits in the square iff 2R <= S. Integer-only checks.
 * Time    : O(1)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll r, s;
    cin >> r >> s;
    if (s * s <= 2 * r * r) cout << "Circle\n";
    else if (2 * r <= s) cout << "Square\n";
    else cout << "Complex\n";
}
