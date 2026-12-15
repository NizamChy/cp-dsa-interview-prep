/*
 * Problem : Common Area (Sheet 6 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/Y
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : The intersection of axis-aligned rectangles is [max x1, min x2] x [max y1, min y2]; area is 0 if either side is empty.
 * Time    : O(T * N)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 1; tc <= t; tc++) {
        int n;
        cin >> n;
        ll lx = LLONG_MIN, ly = LLONG_MIN, hx = LLONG_MAX, hy = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            ll x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            lx = max(lx, min(x1, x2)), hx = min(hx, max(x1, x2));
            ly = max(ly, min(y1, y2)), hy = min(hy, max(y1, y2));
        }
        ll area = max(0LL, hx - lx) * max(0LL, hy - ly);
        cout << "Case #" << tc << ": " << area << "\n";
    }
}
