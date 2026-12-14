/*
 * Problem : Find the City With the Smallest Number of Neighbors at a Threshold Distance (LeetCode 1334)
 * Link    : https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/
 * Pattern : Advanced graphs (all-pairs shortest paths, Floyd-Warshall)
 * Level   : Medium
 *
 * Task    : In a weighted undirected graph, for each city count the other cities within a given
 *           shortest-path distance; return the city with the smallest count, preferring the
 *           largest index on ties.
 * Idea    : We need shortest distances between all pairs, and n <= 100, so Floyd-Warshall in
 *           O(n^3) is the simplest fit. Its invariant: after processing intermediate node k,
 *           d[i][j] is the shortest path from i to j that uses only nodes 0..k in between. Adding
 *           node k either does not help or splits the path into i->k and k->j, both of which
 *           already use only 0..k-1, hence d[i][j] = min(d[i][j], d[i][k] + d[k][j]).
 *           Alternative: Dijkstra from each node, O(n * E log n), better for sparse large graphs.
 * Time    : O(n^3)      Space : O(n^2)
 * Pitfalls: The k loop must be OUTERMOST. Use a large INF that does not overflow when two are
 *           added. Ties go to the larger index (iterate upward with <=).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;  // INF + INF still fits in int
        vector<vector<int>> d(n, vector<int>(n, INF));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        for (auto& e : edges) {
            d[e[0]][e[1]] = min(d[e[0]][e[1]], e[2]);
            d[e[1]][e[0]] = min(d[e[1]][e[0]], e[2]);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        int bestCity = -1, bestCount = INT_MAX;
        for (int i = 0; i < n; ++i) {
            int cnt = 0;
            for (int j = 0; j < n; ++j)
                if (j != i && d[i][j] <= distanceThreshold) ++cnt;
            if (cnt <= bestCount) {  // <= so later (larger) indices win ties
                bestCount = cnt;
                bestCity = i;
            }
        }
        return bestCity;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> e{{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}}; assert(s.findTheCity(4, e, 4) == 3); }
    { vector<vector<int>> e{{0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}}; assert(s.findTheCity(5, e, 2) == 0); }
    { vector<vector<int>> e{{0, 1, 5}}; assert(s.findTheCity(2, e, 1) == 1); }  // edge: nobody reachable, tie -> larger
    { vector<vector<int>> e{{0, 1, 1}, {1, 2, 1}}; assert(s.findTheCity(3, e, 1) == 2); }  // ends see 1 city, middle 2
    cout << "1334-find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance: OK\n";
}
