/*
 * Problem : Rotting Oranges (LeetCode 994)
 * Link    : https://leetcode.com/problems/rotting-oranges/
 * Pattern : Graphs (multi-source BFS)
 * Level   : Medium
 *
 * Task    : Every minute, rotten oranges (2) spoil fresh neighbours (1) up/down/left/right.
 *           Return the minutes until no fresh orange is left, or -1 if some never rot.
 * Idea    : Put ALL initially rotten oranges in the queue at time 0 and run one BFS. BFS from
 *           several sources at once computes, for every cell, the distance to the NEAREST source,
 *           which is exactly the minute it rots (it is infected by whichever rotten orange
 *           reaches it first). Process the queue level by level; each level is one minute. Count
 *           fresh oranges up front and decrement as they rot to detect unreachable ones.
 *           Running a separate BFS per rotten orange would be O((RC)^2).
 * Time    : O(R * C)      Space : O(R * C)
 * Pitfalls: No fresh oranges at all -> 0 (even with no rotten ones). Do not count the last
 *           level if it infected nobody.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int R = (int)grid.size(), C = R ? (int)grid[0].size() : 0;
        queue<pair<int, int>> q;
        int fresh = 0;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (grid[r][c] == 2) q.push({r, c});
                else if (grid[r][c] == 1) ++fresh;
            }
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int minutes = 0;
        while (!q.empty() && fresh > 0) {
            ++minutes;
            for (int k = (int)q.size(); k > 0; --k) {
                auto [r, c] = q.front();
                q.pop();
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C || grid[nr][nc] != 1) continue;
                    grid[nr][nc] = 2;
                    --fresh;
                    q.push({nr, nc});
                }
            }
        }
        return fresh == 0 ? minutes : -1;
    }
};

int main() {
    Solution s;
    { vector<vector<int>> g{{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}; assert(s.orangesRotting(g) == 4); }
    { vector<vector<int>> g{{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}; assert(s.orangesRotting(g) == -1); }  // isolated
    { vector<vector<int>> g{{0, 2}}; assert(s.orangesRotting(g) == 0); }   // edge: nothing fresh
    { vector<vector<int>> g{{0}}; assert(s.orangesRotting(g) == 0); }      // edge: empty cell only
    { vector<vector<int>> g{{1}}; assert(s.orangesRotting(g) == -1); }     // fresh, no source
    { vector<vector<int>> g{{2, 1, 1, 1, 2}}; assert(s.orangesRotting(g) == 2); }  // two sources meet
    cout << "0994-rotting-oranges: OK\n";
}
