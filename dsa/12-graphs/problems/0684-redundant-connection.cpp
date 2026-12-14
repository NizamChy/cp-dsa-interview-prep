/*
 * Problem : Redundant Connection (LeetCode 684)
 * Link    : https://leetcode.com/problems/redundant-connection/
 * Pattern : Graphs (Union-Find / cycle detection in an undirected graph)
 * Level   : Medium
 *
 * Task    : A tree on nodes 1..n got one extra edge. Return an edge whose removal leaves a tree;
 *           if several work, the one appearing last in the input.
 * Idea    : Add edges one by one to a Union-Find. An edge whose two endpoints are already in the
 *           same set closes a cycle, because a path between them already exists. There is exactly
 *           one cycle, and the first edge that closes it is the last cycle edge in input order,
 *           which is exactly the edge the problem asks for. Path compression + union by size make
 *           each operation effectively O(1) (inverse Ackermann).
 * Time    : O(n * alpha(n))      Space : O(n)
 * Pitfalls: Nodes are 1-indexed. Without union by size/rank or compression, find can degrade
 *           to O(n).
 */
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    explicit DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];  // path halving
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b) {  // false if already connected
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        DSU dsu((int)edges.size() + 1);
        for (auto& e : edges)
            if (!dsu.unite(e[0], e[1])) return e;
        return {};
    }
};

int main() {
    Solution s;
    { vector<vector<int>> e{{1, 2}, {1, 3}, {2, 3}}; assert((s.findRedundantConnection(e) == vector<int>{2, 3})); }
    { vector<vector<int>> e{{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}; assert((s.findRedundantConnection(e) == vector<int>{1, 4})); }
    { vector<vector<int>> e{{1, 4}, {3, 4}, {1, 3}, {1, 2}, {4, 5}}; assert((s.findRedundantConnection(e) == vector<int>{1, 3})); }
    { vector<vector<int>> e{{2, 3}, {1, 2}, {1, 3}}; assert((s.findRedundantConnection(e) == vector<int>{1, 3})); }  // edge: n = 3
    cout << "0684-redundant-connection: OK\n";
}
