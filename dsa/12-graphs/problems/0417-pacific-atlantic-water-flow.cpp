/*
 * Problem : Pacific Atlantic Water Flow (LeetCode 417)
 * Link    : https://leetcode.com/problems/pacific-atlantic-water-flow/
 * Pattern : Graphs (reverse multi-source BFS/DFS from the borders)
 * Level   : Medium
 *
 * Task    : Water flows from a cell to a neighbour of equal or lower height. The Pacific touches
 *           the top and left edges, the Atlantic the bottom and right. List cells whose water can
 *           reach both oceans.
 * Idea    : Simulating from every cell is O((RC)^2). Reverse the direction instead: start from
 *           all cells touching an ocean and walk "uphill" (to neighbours with height >= current).
 *           A cell reached this way can drain to that ocean, because the reverse walk is exactly a
 *           downhill path read backwards. Do it once per ocean (multi-source BFS), then take the
 *           cells marked by both.
 * Time    : O(R * C)      Space : O(R * C)
 * Pitfalls: In the reverse walk the condition is h[next] >= h[cur]. Corner cells touch both
 *           oceans. Output order is free (tests sort).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int R = 0, C = 0;

    vector<vector<char>> reach(const vector<vector<int>>& h, vector<pair<int, int>> starts) {
        vector<vector<char>> seen(R, vector<char>(C, 0));
        queue<pair<int, int>> q;
        for (auto [r, c] : starts)
            if (!seen[r][c]) { seen[r][c] = 1; q.push({r, c}); }
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C || seen[nr][nc]) continue;
                if (h[nr][nc] < h[r][c]) continue;  // water could not flow nr,nc -> r,c
                seen[nr][nc] = 1;
                q.push({nr, nc});
            }
        }
        return seen;
    }

public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        R = (int)heights.size();
        C = R ? (int)heights[0].size() : 0;
        if (!R || !C) return {};
        vector<pair<int, int>> pac, atl;
        for (int r = 0; r < R; ++r) { pac.push_back({r, 0}); atl.push_back({r, C - 1}); }
        for (int c = 0; c < C; ++c) { pac.push_back({0, c}); atl.push_back({R - 1, c}); }
        auto P = reach(heights, pac), A = reach(heights, atl);
        vector<vector<int>> res;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                if (P[r][c] && A[r][c]) res.push_back({r, c});
        return res;
    }
};

int main() {
    Solution s;
    auto sorted = [](vector<vector<int>> v) { sort(v.begin(), v.end()); return v; };
    {
        vector<vector<int>> h{{1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4}};
        vector<vector<int>> want{{0, 4}, {1, 3}, {1, 4}, {2, 2}, {3, 0}, {3, 1}, {4, 0}};
        assert((sorted(s.pacificAtlantic(h)) == want));
    }
    {
        vector<vector<int>> h{{1}};  // edge: single cell touches both oceans
        assert((s.pacificAtlantic(h) == vector<vector<int>>{{0, 0}}));
    }
    {
        vector<vector<int>> h{{2, 1}, {1, 2}};
        assert((sorted(s.pacificAtlantic(h)) == vector<vector<int>>{{0, 0}, {0, 1}, {1, 0}, {1, 1}}));
    }
    {
        vector<vector<int>> h{{3, 3, 3}, {3, 1, 3}, {3, 3, 3}};  // the pit drains nowhere
        auto r = sorted(s.pacificAtlantic(h));
        assert(r.size() == 8u);
        assert(find(r.begin(), r.end(), vector<int>{1, 1}) == r.end());
    }
    cout << "0417-pacific-atlantic-water-flow: OK\n";
}
