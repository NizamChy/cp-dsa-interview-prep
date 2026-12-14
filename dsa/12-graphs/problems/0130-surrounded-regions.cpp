/*
 * Problem : Surrounded Regions (LeetCode 130)
 * Link    : https://leetcode.com/problems/surrounded-regions/
 * Pattern : Graphs (flood fill from the border)
 * Level   : Medium
 *
 * Task    : In a grid of 'X' and 'O', flip to 'X' every group of 'O' that is fully enclosed by
 *           'X' (i.e. not connected to the border).
 * Idea    : Deciding "is this region enclosed?" region by region is awkward. Flip the question:
 *           an 'O' survives exactly when it is connected to an 'O' on the border. So flood-fill
 *           from every border 'O' and tag what you reach as safe ('S'). Everything still 'O'
 *           afterwards cannot reach the border, hence is enclosed: turn it into 'X', and turn the
 *           'S' cells back into 'O'.
 * Time    : O(R * C)      Space : O(R * C) queue worst case
 * Pitfalls: Seed from all four borders. Use a temporary marker ('S') so the final pass can map
 *           S -> O and every remaining O -> X in one sweep without confusing the two.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int R = (int)board.size(), C = R ? (int)board[0].size() : 0;
        queue<pair<int, int>> q;
        auto seed = [&](int r, int c) {
            if (board[r][c] == 'O') { board[r][c] = 'S'; q.push({r, c}); }
        };
        for (int r = 0; r < R; ++r) { seed(r, 0); seed(r, C - 1); }
        for (int c = 0; c < C; ++c) { seed(0, c); seed(R - 1, c); }
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C) seed(nr, nc);
            }
        }
        for (auto& row : board)
            for (char& ch : row) ch = (ch == 'S') ? 'O' : 'X';
    }
};

vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& s : rows) g.emplace_back(s.begin(), s.end());
    return g;
}

int main() {
    Solution s;
    { auto b = grid({"XXXX", "XOOX", "XXOX", "XOXX"}); s.solve(b); assert((b == grid({"XXXX", "XXXX", "XXXX", "XOXX"}))); }
    { auto b = grid({"X"}); s.solve(b); assert((b == grid({"X"}))); }               // edge: 1x1
    { auto b = grid({"OO", "OO"}); s.solve(b); assert((b == grid({"OO", "OO"}))); }  // all on border
    { auto b = grid({"XXX", "XOX", "XXX"}); s.solve(b); assert((b == grid({"XXX", "XXX", "XXX"}))); }
    {   // an inner O connected to the border through a path survives
        auto b = grid({"XOXX", "XOOX", "XXOX", "XXXX"});
        s.solve(b);
        assert((b == grid({"XOXX", "XOOX", "XXOX", "XXXX"})));
    }
    cout << "0130-surrounded-regions: OK\n";
}
