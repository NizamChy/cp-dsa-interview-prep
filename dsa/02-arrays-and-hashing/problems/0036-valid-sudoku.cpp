/*
 * Problem : Valid Sudoku (LeetCode 36)
 * Link    : https://leetcode.com/problems/valid-sudoku/
 * Pattern : Arrays & Hashing
 * Level   : Medium
 *
 * Task    : Decide whether a partly filled 9x9 board breaks any Sudoku rule so far (a digit repeated
 *           in a row, a column or a 3x3 box). Solvability is not required.
 * Idea    : One pass over the cells with three "seen" tables: rows[9], cols[9], boxes[9], each a
 *           9-bit mask. Box index is (r / 3) * 3 + c / 3. A bit already set means a duplicate.
 *           Why that is enough: every rule says "a digit appears at most once in this unit", so each
 *           unit only has to remember which digits it has seen; the first repeat breaks a rule.
 * Time    : O(81) = O(1)      Space : O(1)
 * Pitfalls: Box index formula; '.' cells must be skipped; a valid-looking board may still be
 *           unsolvable, which is fine for this problem.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int rows[9] = {}, cols[9] = {}, boxes[9] = {};
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') continue;
                int bit = 1 << (board[r][c] - '1');
                int b = (r / 3) * 3 + c / 3;
                if ((rows[r] & bit) || (cols[c] & bit) || (boxes[b] & bit)) return false;
                rows[r] |= bit;
                cols[c] |= bit;
                boxes[b] |= bit;
            }
        return true;
    }
};

vector<vector<char>> parse(const vector<string>& lines) {
    vector<vector<char>> board;
    for (const string& line : lines) board.emplace_back(line.begin(), line.end());
    return board;
}

int main() {
    Solution s;
    vector<string> valid{
        "53..7....", "6..195...", ".98....6.",
        "8...6...3", "4..8.3..1", "7...2...6",
        ".6....28.", "...419..5", "....8..79"};
    { auto b = parse(valid); assert(s.isValidSudoku(b)); }
    {
        auto lines = valid;
        lines[0][0] = '8';  // now column 0 has two 8s and the top-left box has two 8s
        auto b = parse(lines);
        assert(!s.isValidSudoku(b));
    }
    {
        vector<string> empty(9, string(9, '.'));  // edge: nothing filled is valid
        auto b = parse(empty);
        assert(s.isValidSudoku(b));
    }
    {
        vector<string> box(9, string(9, '.'));
        box[0][0] = '5';
        box[2][2] = '5';  // different row and column, same 3x3 box
        auto b = parse(box);
        assert(!s.isValidSudoku(b));
    }
    cout << "0036-valid-sudoku: OK\n";
}
