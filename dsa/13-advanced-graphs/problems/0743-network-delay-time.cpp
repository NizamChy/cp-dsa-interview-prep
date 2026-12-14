/*
 * Problem : Network Delay Time (LeetCode 743)
 * Link    : https://leetcode.com/problems/network-delay-time/
 * Pattern : Advanced graphs (Dijkstra, single-source shortest paths)
 * Level   : Medium
 *
 * Task    : A signal starts at node k and travels along directed edges with positive delays.
 *           Return the time until every node has received it, or -1 if some never will.
 * Idea    : Each node receives the signal at its shortest-path distance from k, so the answer is
 *           the largest shortest-path distance. Dijkstra: repeatedly settle the unsettled node with
 *           the smallest tentative distance (min-heap) and relax its outgoing edges. Why that
 *           node's distance is final: all weights are non-negative, so any other route to it
 *           would pass through a node that is already at least as far, and could only be longer.
 *           Stale heap entries (a node pushed several times) are skipped with the d > dist check
 *           instead of a decrease-key operation.
 * Time    : O((V + E) log V)      Space : O(V + E)
 * Pitfalls: Nodes are 1-indexed. Unreachable node -> -1. Negative weights break Dijkstra
 *           (use Bellman-Ford).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);  // u -> (v, w)
        for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});
        const int INF = INT_MAX;
        vector<int> dist(n + 1, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;  // (dist, node)
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;  // stale entry
            for (auto [v, w] : adj[u])
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
        }
        int ans = *max_element(dist.begin() + 1, dist.end());
        return ans == INF ? -1 : ans;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> t{{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}; assert(s.networkDelayTime(t, 4, 2) == 2); }
    { vector<vector<int>> t{{1, 2, 1}}; assert(s.networkDelayTime(t, 2, 1) == 1); }
    { vector<vector<int>> t{{1, 2, 1}}; assert(s.networkDelayTime(t, 2, 2) == -1); }       // edge: unreachable
    { vector<vector<int>> t{{1, 2, 5}, {1, 3, 1}, {3, 2, 1}}; assert(s.networkDelayTime(t, 3, 1) == 2); }  // detour is shorter
    { vector<vector<int>> t; assert(s.networkDelayTime(t, 1, 1) == 0); }                   // single node
    cout << "0743-network-delay-time: OK\n";
}
