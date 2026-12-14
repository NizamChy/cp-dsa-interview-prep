/*
 * Problem : Number of Islands (LeetCode 200)
 * Link    : https://leetcode.com/problems/number-of-islands/
 * Pattern : Graphs (grid flood fill / connected components)
 * Level   : Medium
 *
 * Task    : Count groups of '1' cells connected up/down/left/right in a grid of '1' (land) and
 *           '0' (water).
 * Idea    : Treat each land cell as a node with edges to adjacent land cells; an island is a
 *           connected component. Scan the grid; every time we meet unvisited land we have found a
 *           new island, so count it and flood-fill (BFS) the whole component, marking it visited
 *           ('0') so no cell of it can be counted again. Each cell is visited a constant number of
 *           times. BFS with an explicit queue avoids recursion depth problems on a 300x300 grid
 *           that is all land; recursive DFS or Union-Find also work.
 * Time    : O(R * C)      Space : O(min(R, C)) queue (O(R*C) worst for DFS recursion)
 * Pitfalls: Mark cells when they are pushed, not when popped, or a cell can be queued many times.
 *           Diagonals do not connect. Mutating the input is fine here; say so (or use visited[]).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int R = (int)grid.size(), C = R ? (int)grid[0].size() : 0;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int islands = 0;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (grid[r][c] != '1') continue;
                ++islands;
                queue<pair<int, int>> q;
                q.push({r, c});
                grid[r][c] = '0';  // mark on push
                while (!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx < 0 || nx >= R || ny < 0 || ny >= C || grid[nx][ny] != '1') continue;
                        grid[nx][ny] = '0';
                        q.push({nx, ny});
                    }
                }
            }
        return islands;
    }
};

vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& s : rows) g.emplace_back(s.begin(), s.end());
    return g;
}

int main() {
    Solution s;
    { auto g = grid({"11110", "11010", "11000", "00000"}); assert(s.numIslands(g) == 1); }
    { auto g = grid({"11000", "11000", "00100", "00011"}); assert(s.numIslands(g) == 3); }
    { auto g = grid({"000", "000"}); assert(s.numIslands(g) == 0); }  // edge: all water
    { auto g = grid({"1"}); assert(s.numIslands(g) == 1); }           // edge: 1x1 land
    { auto g = grid({"101", "010", "101"}); assert(s.numIslands(g) == 5); }  // diagonals don't join
    cout << "0200-number-of-islands: OK\n";
}
