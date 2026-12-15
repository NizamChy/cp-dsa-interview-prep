/*
 * Problem : Triangle (Sheet 10 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/Z
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : A triangle is right-angled if it is non-degenerate and some vertex has a zero dot
 *           product of its two edge vectors. For ALMOST, try moving each vertex by one unit in
 *           each of the 4 directions and re-check.
 * Time    : O(1)
 * Tags    : geometry, brute force
 */
#include <bits/stdc++.h>
using namespace std;

bool isRight(const array<int, 6> &p) {
    int x1 = p[0], y1 = p[1], x2 = p[2], y2 = p[3], x3 = p[4], y3 = p[5];
    long long cross = 1LL * (x2 - x1) * (y3 - y1) - 1LL * (y2 - y1) * (x3 - x1);
    if (cross == 0) return false;  // degenerate
    auto dot = [](int ax, int ay, int bx, int by, int cx, int cy) {
        // angle at A between AB and AC
        return 1LL * (bx - ax) * (cx - ax) + 1LL * (by - ay) * (cy - ay);
    };
    return dot(x1, y1, x2, y2, x3, y3) == 0 || dot(x2, y2, x1, y1, x3, y3) == 0 ||
           dot(x3, y3, x1, y1, x2, y2) == 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    array<int, 6> p;
    for (auto &v : p) cin >> v;

    if (isRight(p)) { cout << "RIGHT\n"; return 0; }

    const int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    for (int v = 0; v < 3; v++)
        for (int d = 0; d < 4; d++) {
            array<int, 6> q = p;
            q[2 * v] += dx[d];
            q[2 * v + 1] += dy[d];
            if (isRight(q)) { cout << "ALMOST\n"; return 0; }
        }
    cout << "NEITHER\n";
    return 0;
}
