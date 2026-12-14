/*
 * Problem : Sudoku Solver (LeetCode 37)
 * Link    : https://leetcode.com/problems/sudoku-solver/
 * Pattern : Backtracking with bitmasks + most-constrained-cell heuristic
 * Level   : Hard
 *
 * Task    : Fill the empty cells ('.') of a 9x9 Sudoku in place so every row, column and 3x3 box
 *           contains 1-9 once. The puzzle has exactly one solution.
 * Idea    : Keep one 9-bit mask per row, column and box of digits already used; the digits
 *           allowed in a cell are ~(row | col | box), computed in O(1). Backtracking tries each
 *           allowed digit, recurses, and undoes it if the rest cannot be completed. That is
 *           exhaustive, so it always finds the solution. To make it fast, always fill the empty
 *           cell with the FEWEST allowed digits next (MRV): a cell with 0 options exposes a dead
 *           end immediately, and a cell with 1 option is forced, so the search tree stays tiny.
 * Time    : exponential in the worst case, milliseconds in practice      Space : O(81)
 * Pitfalls: Box index is (r / 3) * 3 + c / 3. Undo all three masks on backtrack. Return as soon
 *           as the board is complete so the final state is not undone.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int rowM[9] = {}, colM[9] = {}, boxM[9] = {};
    vector<pair<int, int>> empties;

    static int box(int r, int c) { return (r / 3) * 3 + c / 3; }

    bool solve(vector<vector<char>>& b, int filled) {
        if (filled == (int)empties.size()) return true;
        // Pick the unfilled empty cell with the fewest candidates (MRV).
        int bestIdx = -1, bestCount = 10, bestMask = 0;
        for (int k = filled; k < (int)empties.size(); ++k) {
            auto [r, c] = empties[k];
            int mask = ~(rowM[r] | colM[c] | boxM[box(r, c)]) & 0x1FF;
            int cnt = __builtin_popcount(mask);
            if (cnt < bestCount) { bestCount = cnt; bestIdx = k; bestMask = mask; }
            if (cnt <= 1) break;
        }
        if (bestCount == 0) return false;  // dead end
        swap(empties[filled], empties[bestIdx]);  // move the chosen cell into the "filled" prefix
        auto [r, c] = empties[filled];
        for (int mask = bestMask; mask; mask &= mask - 1) {
            int d = __builtin_ctz(mask);  // digit d + 1
            int bit = 1 << d;
            rowM[r] |= bit; colM[c] |= bit; boxM[box(r, c)] |= bit;
            b[r][c] = char('1' + d);
            if (solve(b, filled + 1)) return true;
            rowM[r] ^= bit; colM[c] ^= bit; boxM[box(r, c)] ^= bit;
        }
        b[r][c] = '.';
        swap(empties[filled], empties[bestIdx]);
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        fill(rowM, rowM + 9, 0); fill(colM, colM + 9, 0); fill(boxM, boxM + 9, 0);
        empties.clear();
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') { empties.push_back({r, c}); continue; }
                int bit = 1 << (board[r][c] - '1');
                rowM[r] |= bit; colM[c] |= bit; boxM[box(r, c)] |= bit;
            }
        solve(board, 0);
    }
};

vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& s : rows) g.emplace_back(s.begin(), s.end());
    return g;
}

// A full board is valid if every row, column and box holds 1..9 exactly once.
bool validComplete(const vector<vector<char>>& b) {
    for (int i = 0; i < 9; ++i) {
        int rm = 0, cm = 0, bm = 0;
        for (int j = 0; j < 9; ++j) {
            char x = b[i][j], y = b[j][i], z = b[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3];
            if (x < '1' || x > '9' || y < '1' || y > '9' || z < '1' || z > '9') return false;
            rm |= 1 << (x - '1'); cm |= 1 << (y - '1'); bm |= 1 << (z - '1');
        }
        if (rm != 0x1FF || cm != 0x1FF || bm != 0x1FF) return false;
    }
    return true;
}

bool keepsGivens(const vector<vector<char>>& puzzle, const vector<vector<char>>& solved) {
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c)
            if (puzzle[r][c] != '.' && puzzle[r][c] != solved[r][c]) return false;
    return true;
}

int main() {
    Solution s;
    const auto solution = grid({"534678912", "672195348", "198342567", "859761423", "426853791",
                                "713924856", "961537284", "287419635", "345286179"});
    {
        auto puzzle = grid({"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                            "7...2...6", ".6....28.", "...419..5", "....8..79"});
        auto b = puzzle;
        s.solveSudoku(b);
        assert(validComplete(b));
        assert(keepsGivens(puzzle, b));
        assert((b == solution));  // the puzzle's unique solution
    }
    {
        auto b = solution;  // edge: one blank cell
        b[4][4] = '.';
        s.solveSudoku(b);
        assert((b == solution));
    }
    {
        auto b = solution;  // edge: already solved, nothing to do
        s.solveSudoku(b);
        assert((b == solution));
    }
    {
        vector<vector<char>> b(9, vector<char>(9, '.'));  // empty board: any valid grid
        s.solveSudoku(b);
        assert(validComplete(b));
    }
    cout << "0037-sudoku-solver: OK\n";
}
