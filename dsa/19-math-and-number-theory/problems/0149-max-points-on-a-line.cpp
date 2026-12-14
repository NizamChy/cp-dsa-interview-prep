/*
 * Problem : Max Points on a Line (LeetCode 149)
 * Link    : https://leetcode.com/problems/max-points-on-a-line/
 * Pattern : Math / Geometry + Hashing
 * Level   : Hard
 *
 * Task    : Given distinct points in the plane, find the largest number of them lying on one
 *           straight line.
 * Idea    : Checking every line through every pair against all points is O(n^3). Instead fix an
 *           anchor point i: two other points lie on the same line through i exactly when their
 *           direction vectors from i are parallel. Reduce each direction (dx, dy) to a canonical
 *           form - divide by gcd(|dx|, |dy|) and force a sign (dx > 0, or dx == 0 and dy > 0) -
 *           and count equal keys in a hash map. Exact integers avoid floating-point slopes.
 * Time    : O(n^2 log C)      Space : O(n)
 * Pitfalls: Vertical lines (dx = 0) and horizontal (dy = 0); -1/2 vs 1/-2 must map to one key;
 *           a single point answers 1; floating slopes give false equal/unequal results.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size(), best = min(n, 1);
        for (int i = 0; i < n; ++i) {
            map<pair<int, int>, int> sameDir;
            for (int j = i + 1; j < n; ++j) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                int g = __gcd(abs(dx), abs(dy));  // > 0 because points are distinct
                dx /= g; dy /= g;
                if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
                best = max(best, ++sameDir[{dx, dy}] + 1);  // +1 for the anchor
            }
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> p{{1, 1}, {2, 2}, {3, 3}}; assert(s.maxPoints(p) == 3); }
    { vector<vector<int>> p{{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}}; assert(s.maxPoints(p) == 4); }
    { vector<vector<int>> p{{0, 0}}; assert(s.maxPoints(p) == 1); }                            // edge
    { vector<vector<int>> p{{0, 0}, {0, 1}, {0, 2}, {1, 0}}; assert(s.maxPoints(p) == 3); }    // vertical
    { vector<vector<int>> p{{0, 0}, {1, -1}, {-1, 1}, {2, -2}, {3, 3}}; assert(s.maxPoints(p) == 4); }  // sign normalisation
    cout << "0149-max-points-on-a-line: OK\n";
}
