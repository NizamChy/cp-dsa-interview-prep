/*
 * Problem : Max Area of Island (LeetCode 695)
 * Link    : https://leetcode.com/problems/max-area-of-island/
 * Pattern : Graphs (grid flood fill, component size)
 * Level   : Medium
 *
 * Task    : In a 0/1 grid, return the size of the largest 4-directionally connected group of 1s.
 * Idea    : Same flood fill as Number of Islands, but each fill returns how many cells it
 *           visited. Every land cell belongs to exactly one island and is zeroed the first time
 *           it is reached, so each fill counts its island exactly once and the maximum over all
 *           fills is the answer. An iterative stack keeps the recursion depth bounded.
 * Time    : O(R * C)      Space : O(R * C) worst case for the stack
 * Pitfalls: Grid with no land returns 0. Zero the cell when pushing it.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int R = (int)grid.size(), C = R ? (int)grid[0].size() : 0;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int best = 0;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (grid[r][c] != 1) continue;
                int area = 0;
                vector<pair<int, int>> st{{r, c}};
                grid[r][c] = 0;
                while (!st.empty()) {
                    auto [x, y] = st.back();
                    st.pop_back();
                    ++area;
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx < 0 || nx >= R || ny < 0 || ny >= C || grid[nx][ny] != 1) continue;
                        grid[nx][ny] = 0;
                        st.push_back({nx, ny});
                    }
                }
                best = max(best, area);
            }
        return best;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{0, 0, 0, 0, 0, 0, 0, 0}}; assert(s.maxAreaOfIsland(g) == 0); }  // edge: no land
    { vector<vector<int>> g{{1, 1, 0}, {1, 0, 0}, {0, 0, 1}}; assert(s.maxAreaOfIsland(g) == 3); }
    { vector<vector<int>> g{{1, 1}, {1, 1}}; assert(s.maxAreaOfIsland(g) == 4); }
    {
        vector<vector<int>> g{{0, 0, 1, 0, 0},
                              {0, 1, 1, 1, 0},
                              {0, 0, 1, 0, 1},
                              {1, 0, 0, 1, 1}};
        assert(s.maxAreaOfIsland(g) == 5);  // the plus shape
    }
    cout << "0695-max-area-of-island: OK\n";
}
