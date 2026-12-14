/*
 * Problem : Detect Squares (LeetCode 2013)
 * Link    : https://leetcode.com/problems/detect-squares/
 * Pattern : Math / Geometry + Hashing
 * Level   : Medium
 *
 * Task    : Support adding points (duplicates allowed) and, for a query point, counting the ways
 *           to pick three stored points that form an axis-aligned square of positive area with it.
 * Idea    : An axis-aligned square is fixed by the query point plus a second corner in the same
 *           column (x, y2): the side is d = y2 - y and the other two corners must be
 *           (x +/- d, y) and (x +/- d, y2). So only iterate the points sharing the query's x and
 *           look up the other two corners by hash. Multiplicities multiply because each copy of
 *           each corner gives a different choice of three points.
 * Time    : add O(1); count O(points in the query's column)      Space : O(distinct points)
 * Pitfalls: d = 0 (zero-area squares must be skipped); both directions x - d and x + d;
 *           duplicate points multiply the count; the query point itself is not stored.
 */
#include <bits/stdc++.h>
using namespace std;

class DetectSquares {
    unordered_map<int, unordered_map<int, int>> byX;  // x -> (y -> how many copies)

    int copiesAt(int x, int y) const {
        auto col = byX.find(x);
        if (col == byX.end()) return 0;
        auto cell = col->second.find(y);
        return cell == col->second.end() ? 0 : cell->second;
    }

public:
    DetectSquares() {}

    void add(vector<int> point) { ++byX[point[0]][point[1]]; }

    int count(vector<int> point) {
        int x = point[0], y = point[1];
        auto col = byX.find(x);
        if (col == byX.end()) return 0;
        long long total = 0;
        for (const auto& [y2, c] : col->second) {
            if (y2 == y) continue;  // side length 0
            int d = y2 - y;
            for (int x2 : {x - d, x + d})
                total += 1LL * c * copiesAt(x2, y) * copiesAt(x2, y2);
        }
        return static_cast<int>(total);
    }
};

int main() {
    {
        DetectSquares ds;
        ds.add({3, 10}); ds.add({11, 2}); ds.add({3, 2});
        assert(ds.count({11, 10}) == 1);
        assert(ds.count({14, 8}) == 0);   // no points in that column
        ds.add({11, 2});                  // duplicate point
        assert(ds.count({11, 10}) == 2);
    }
    {   // squares on both sides of the query column, with duplicates
        DetectSquares ds;
        ds.add({0, 1}); ds.add({1, 0}); ds.add({1, 0}); ds.add({1, 1});
        assert(ds.count({0, 0}) == 2);
        ds.add({-1, 0}); ds.add({-1, 1});
        assert(ds.count({0, 0}) == 3);
    }
    {   // edge: query equals a stored point -> side 0 is ignored
        DetectSquares ds;
        ds.add({5, 5});
        assert(ds.count({5, 5}) == 0);
    }
    cout << "2013-detect-squares: OK\n";
}
