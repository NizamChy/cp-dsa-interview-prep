/*
 * Problem : Circle Task (Sheet 6 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/T
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : A point belongs to the circle iff dx^2 + dy^2 <= R^2; compare squared distances exactly in __int128 (no sqrt).
 * Time    : O(n)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll x, y, r;
    int n;
    cin >> x >> y >> r >> n;
    while (n--) {
        ll px, py;
        cin >> px >> py;
        __int128 dx = px - x, dy = py - y;
        bool inside = dx * dx + dy * dy <= (__int128)r * r;
        cout << (inside ? "YES" : "NO") << "\n";
    }
}
