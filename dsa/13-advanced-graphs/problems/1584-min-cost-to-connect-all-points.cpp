/*
 * Problem : Min Cost to Connect All Points (LeetCode 1584)
 * Link    : https://leetcode.com/problems/min-cost-to-connect-all-points/
 * Pattern : Advanced graphs (minimum spanning tree: Prim and Kruskal)
 * Level   : Medium
 *
 * Task    : Connect all points on a plane so every pair is linked through some path, where an
 *           edge costs the Manhattan distance between its ends; minimise the total cost.
 * Idea    : This is the minimum spanning tree of the complete graph. Both classic algorithms rely
 *           on the cut property: for any split of the vertices into two sides, the cheapest edge
 *           crossing the split belongs to some MST, so taking it is never a mistake.
 *           Prim grows one tree, each time adding the cheapest edge leaving it. The graph is dense
 *           (E = V^2/2), so the O(V^2) array version (no heap) is the best fit.
 *           Kruskal sorts all edges and adds each one that joins two different Union-Find sets;
 *           O(E log E) = O(V^2 log V) here, better suited to sparse graphs.
 * Time    : Prim O(V^2); Kruskal O(V^2 log V)      Space : O(V) Prim; O(V^2) Kruskal edges
 * Pitfalls: One point -> cost 0. Kruskal can stop after V-1 edges. Prim must not reuse a
 *           vertex already in the tree.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static int manhattan(const vector<int>& a, const vector<int>& b) {
        return abs(a[0] - b[0]) + abs(a[1] - b[1]);
    }

public:
    // Prim, dense version: best[v] = cheapest edge from the tree to v.
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = (int)points.size();
        vector<int> best(n, INT_MAX);
        vector<bool> inTree(n, false);
        best[0] = 0;
        int total = 0;
        for (int it = 0; it < n; ++it) {
            int u = -1;
            for (int v = 0; v < n; ++v)
                if (!inTree[v] && (u == -1 || best[v] < best[u])) u = v;
            inTree[u] = true;
            total += best[u];
            for (int v = 0; v < n; ++v)
                if (!inTree[v]) best[v] = min(best[v], manhattan(points[u], points[v]));
        }
        return total;
    }

    // Kruskal: sort edges, add the ones that join two components.
    int minCostKruskal(vector<vector<int>>& points) {
        int n = (int)points.size();
        vector<tuple<int, int, int>> edges;  // (cost, u, v)
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) edges.emplace_back(manhattan(points[i], points[j]), i, j);
        sort(edges.begin(), edges.end());
        vector<int> parent(n), sz(n, 1);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> root = [&](int x) { return parent[x] == x ? x : parent[x] = root(parent[x]); };
        int total = 0, used = 0;
        for (auto& [w, u, v] : edges) {
            if (used == n - 1) break;
            int a = root(u), b = root(v);
            if (a == b) continue;
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
            total += w;
            ++used;
        }
        return total;
    }
};

int main() {
    Solution s;
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}, 20},
        {{{3, 12}, {-2, 5}, {-4, 1}}, 18},
        {{{0, 0}}, 0},                            // edge: single point
        {{{0, 0}, {1, 1}, {1, 0}, {-1, 1}}, 4},
        {{{-1000000, -1000000}, {1000000, 1000000}}, 4000000},  // large coordinates
    };
    for (auto& [p, want] : tests) {
        auto a = p, b = p;
        assert(s.minCostConnectPoints(a) == want);
        assert(s.minCostKruskal(b) == want);
    }
    cout << "1584-min-cost-to-connect-all-points: OK\n";
}
