/*
 * Problem : Cheapest Flights Within K Stops (LeetCode 787)
 * Link    : https://leetcode.com/problems/cheapest-flights-within-k-stops/
 * Pattern : Advanced graphs (Bellman-Ford limited to k+1 edges)
 * Level   : Medium
 *
 * Task    : Find the cheapest price from src to dst using at most k intermediate stops
 *           (so at most k+1 flights), or -1 if impossible.
 * Idea    : Bellman-Ford's invariant: after round i, dist[v] is the cheapest cost of reaching v
 *           using at most i edges. So run exactly k+1 rounds of relaxing every flight. The key
 *           detail is to relax from a COPY of the previous round's distances; relaxing in place
 *           could chain several flights inside one round and silently exceed the stop limit.
 *           Plain Dijkstra is wrong here because the cheapest partial route might use too many
 *           stops while a pricier one with fewer stops is the only one that can finish.
 *           (A BFS by levels with pruning, or Dijkstra on (node, stops) states, also works.)
 * Time    : O(k * E)      Space : O(V)
 * Pitfalls: k stops = k+1 edges. Use a snapshot per round. Skip relaxing from unreachable (INF).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int INF = INT_MAX;
        vector<int> dist(n, INF);
        dist[src] = 0;
        for (int round = 0; round <= k; ++round) {
            vector<int> prev = dist;  // costs using at most `round` flights
            for (auto& f : flights) {
                int u = f[0], v = f[1], w = f[2];
                if (prev[u] == INF) continue;
                if (prev[u] + w < dist[v]) dist[v] = prev[u] + w;
            }
        }
        return dist[dst] == INF ? -1 : dist[dst];
    }
};

int main() {
    Solution s;
    {
        vector<vector<int>> f{{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
        assert(s.findCheapestPrice(4, f, 0, 3, 1) == 700);  // 0->1->3; 0->1->2->3 needs 2 stops
    }
    {
        vector<vector<int>> f{{0, 1, 100}, {1, 2, 100}, {0, 2, 500}};
        assert(s.findCheapestPrice(3, f, 0, 2, 1) == 200);
        assert(s.findCheapestPrice(3, f, 0, 2, 0) == 500);  // edge: no stops allowed
    }
    {
        vector<vector<int>> f{{0, 1, 100}};
        assert(s.findCheapestPrice(3, f, 0, 2, 1) == -1);   // unreachable
    }
    {
        // In-place relaxation would wrongly find 0->1->2->3 = 3 with k = 0.
        vector<vector<int>> f{{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {0, 3, 10}};
        assert(s.findCheapestPrice(4, f, 0, 3, 0) == 10);
        assert(s.findCheapestPrice(4, f, 0, 3, 2) == 3);
    }
    cout << "0787-cheapest-flights-within-k-stops: OK\n";
}
