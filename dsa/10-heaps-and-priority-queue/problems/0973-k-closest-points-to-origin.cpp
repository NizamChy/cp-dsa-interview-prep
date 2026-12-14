/*
 * Problem : K Closest Points to Origin (LeetCode 973)
 * Link    : https://leetcode.com/problems/k-closest-points-to-origin/
 * Pattern : Heaps (size-k max-heap) / Quickselect
 * Level   : Medium
 *
 * Task    : Return any k points with the smallest Euclidean distance to (0, 0).
 * Idea    : Keep the k closest points seen so far in a MAX-heap keyed by squared distance. The
 *           top is the farthest of the current candidates; a new point closer than it replaces
 *           it. Correct because the top is always the worst of the best k, so anything farther
 *           than the top cannot belong to the answer. Squared distance keeps the same order as
 *           the real distance (sqrt is monotonic) and stays exact in integers.
 *           Alternatives: sort all O(n log n); nth_element / quickselect O(n) average
 *           (kClosestSelect below).
 * Time    : O(n log k) heap, O(n) average quickselect      Space : O(k)
 * Pitfalls: x*x + y*y fits in int for |x|,|y| <= 10^4 but use long long to be safe. Output order
 *           is free, so tests sort before comparing.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static long long d2(const vector<int>& p) { return 1LL * p[0] * p[0] + 1LL * p[1] * p[1]; }

public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<long long, int>> pq;  // (dist^2, index), max on top
        for (int i = 0; i < (int)points.size(); ++i) {
            pq.push({d2(points[i]), i});
            if ((int)pq.size() > k) pq.pop();  // drop the farthest
        }
        vector<vector<int>> res;
        while (!pq.empty()) {
            res.push_back(points[pq.top().second]);
            pq.pop();
        }
        return res;
    }

    vector<vector<int>> kClosestSelect(vector<vector<int>> points, int k) {
        nth_element(points.begin(), points.begin() + k, points.end(),
                    [](const vector<int>& a, const vector<int>& b) { return d2(a) < d2(b); });
        return vector<vector<int>>(points.begin(), points.begin() + k);
    }
};

vector<vector<int>> sorted(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    {
        vector<vector<int>> p{{1, 3}, {-2, 2}};
        assert((sorted(s.kClosest(p, 1)) == vector<vector<int>>{{-2, 2}}));
        assert((sorted(s.kClosestSelect(p, 1)) == vector<vector<int>>{{-2, 2}}));
    }
    {
        vector<vector<int>> p{{3, 3}, {5, -1}, {-2, 4}};
        assert((sorted(s.kClosest(p, 2)) == vector<vector<int>>{{-2, 4}, {3, 3}}));
        assert((sorted(s.kClosestSelect(p, 2)) == vector<vector<int>>{{-2, 4}, {3, 3}}));
    }
    {
        vector<vector<int>> p{{0, 1}, {1, 0}};  // edge: k == n
        assert((sorted(s.kClosest(p, 2)) == vector<vector<int>>{{0, 1}, {1, 0}}));
        assert((sorted(s.kClosestSelect(p, 2)) == vector<vector<int>>{{0, 1}, {1, 0}}));
    }
    {
        vector<vector<int>> p{{10000, 10000}, {-10000, -10000}, {0, 0}};  // large coordinates
        assert((s.kClosest(p, 1) == vector<vector<int>>{{0, 0}}));
    }
    cout << "0973-k-closest-points-to-origin: OK\n";
}
