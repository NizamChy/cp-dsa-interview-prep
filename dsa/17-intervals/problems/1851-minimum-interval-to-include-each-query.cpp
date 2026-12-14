/*
 * Problem : Minimum Interval to Include Each Query (LeetCode 1851)
 * Link    : https://leetcode.com/problems/minimum-interval-to-include-each-query/
 * Pattern : Intervals / offline queries + sweep + min-heap
 * Level   : Hard
 *
 * Task    : For each query point, report the length (right - left + 1) of the shortest interval containing it, or -1.
 * Idea    : Answer queries OFFLINE in increasing order. Sweep: push every interval whose start <= q into a
 *           min-heap keyed by (length, right end). Pop heap tops whose right end < q - they ended before q
 *           and, since later queries are even larger, they are useless forever (lazy deletion). The top is
 *           then the shortest interval covering q. Each interval is pushed and popped once.
 *           Brute force checks all intervals per query: O(n * q).
 * Time    : O((n + q) log n + q log q)      Space : O(n + q)
 * Pitfalls: Remember original query positions (sort indices, not values). Length is inclusive (+1).
 *           Only pop expired intervals from the top; deeper stale ones get popped later when they surface.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals, vector<int>& queries) {
        sort(intervals.begin(), intervals.end());
        vector<int> order(queries.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a] < queries[b]; });

        using P = pair<int, int>;  // (length, right end)
        priority_queue<P, vector<P>, greater<P>> heap;
        vector<int> ans(queries.size(), -1);
        size_t i = 0;
        for (int qi : order) {
            int q = queries[qi];
            while (i < intervals.size() && intervals[i][0] <= q) {
                heap.push({intervals[i][1] - intervals[i][0] + 1, intervals[i][1]});
                ++i;
            }
            while (!heap.empty() && heap.top().second < q) heap.pop();  // ended before q
            if (!heap.empty()) ans[qi] = heap.top().first;
        }
        return ans;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> iv{{1, 4}, {2, 4}, {3, 6}, {4, 4}}; vector<int> q{2, 3, 4, 5};
      assert((s.minInterval(iv, q) == vector<int>{3, 3, 1, 4})); }
    { vector<vector<int>> iv{{2, 3}, {2, 5}, {1, 8}, {20, 25}}; vector<int> q{2, 19, 5, 22};
      assert((s.minInterval(iv, q) == vector<int>{2, -1, 4, 6})); }
    { vector<vector<int>> iv{{5, 5}}; vector<int> q{4, 5, 6};
      assert((s.minInterval(iv, q) == vector<int>{-1, 1, -1})); }      // edge: point interval, misses around it
    { vector<vector<int>> iv{{1, 10}}; vector<int> q{3, 3};
      assert((s.minInterval(iv, q) == vector<int>{10, 10})); }         // duplicate queries
    cout << "1851-minimum-interval-to-include-each-query: OK\n";
}
