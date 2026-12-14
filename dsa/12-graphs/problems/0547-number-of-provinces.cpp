/*
 * Problem : Number of Provinces (LeetCode 547)
 * Link    : https://leetcode.com/problems/number-of-provinces/
 * Pattern : Graphs (connected components on an adjacency matrix; Union-Find)
 * Level   : Medium
 *
 * Task    : Given an n x n symmetric matrix where 1 means two cities are directly linked, count
 *           the groups of cities that are linked directly or indirectly.
 * Idea    : Each province is a connected component. Start with n separate sets and union every
 *           linked pair; every successful union merges two components into one, so the answer is
 *           n minus the number of successful unions. (DFS from each unvisited city works equally
 *           well: each DFS start is a new component.) The input is an adjacency MATRIX, so
 *           reading it is already O(n^2); only the upper triangle needs scanning.
 * Time    : O(n^2 * alpha(n))      Space : O(n)
 * Pitfalls: The diagonal is always 1 (self-links) and must not be counted as a merge.
 */
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    explicit DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }  // full compression
    bool unite(int a, int b) {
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
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = (int)isConnected.size();
        DSU dsu(n);
        int components = n;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (isConnected[i][j] && dsu.unite(i, j)) --components;
        return components;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> m{{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}; assert(s.findCircleNum(m) == 2); }
    { vector<vector<int>> m{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}; assert(s.findCircleNum(m) == 3); }
    { vector<vector<int>> m{{1}}; assert(s.findCircleNum(m) == 1); }  // edge: one city
    { vector<vector<int>> m{{1, 0, 0, 1}, {0, 1, 1, 0}, {0, 1, 1, 1}, {1, 0, 1, 1}}; assert(s.findCircleNum(m) == 1); }
    cout << "0547-number-of-provinces: OK\n";
}
