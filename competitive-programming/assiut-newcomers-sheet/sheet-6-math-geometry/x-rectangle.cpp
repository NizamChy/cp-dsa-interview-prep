/*
 * Problem : Rectangle (Sheet 6 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/X
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : The axis-aligned rectangle is [min x, max x] x [min y, max y] over the four corners; boundary points count as inside.
 * Time    : O(n)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int minX = INT_MAX, maxX = INT_MIN, minY = INT_MAX, maxY = INT_MIN;
    for (int i = 0; i < 4; i++) {
        int x, y;
        cin >> x >> y;
        minX = min(minX, x), maxX = max(maxX, x);
        minY = min(minY, y), maxY = max(maxY, y);
    }
    int n;
    cin >> n;
    while (n--) {
        int x, y;
        cin >> x >> y;
        bool in = minX <= x && x <= maxX && minY <= y && y <= maxY;
        cout << (in ? "YES" : "NO") << "\n";
    }
}
