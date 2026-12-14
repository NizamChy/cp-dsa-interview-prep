/*
 * Problem : N-Queens (LeetCode 51)
 * Link    : https://leetcode.com/problems/n-queens/
 * Pattern : Backtracking with constraint sets
 * Level   : Hard
 *
 * Task    : Place n queens on an n x n board so that none attack each other, listing every board.
 * Idea    : Two queens in one row always attack, so each row holds exactly one queen: place them
 *           row by row and only choose the column. A column c in row r is safe iff the column,
 *           the "\" diagonal (r - c is constant along it) and the "/" diagonal (r + c is constant)
 *           are all unused. Tracking these three sets as boolean arrays makes the check O(1), and
 *           any partial board that already has a conflict is abandoned immediately, which prunes
 *           almost all of the n^n raw placements.
 * Time    : O(n!) roughly (row r has at most n - r safe columns)      Space : O(n)
 * Pitfalls: Offset r - c by n - 1 to index an array. Undo all three marks and the board cell
 *           when backtracking. n = 2 and n = 3 have no solutions.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int n = 0;
    vector<bool> col, diag, anti;  // diag index r - c + n - 1, anti index r + c
    vector<string> board;
    vector<vector<string>> res;

    void place(int r) {
        if (r == n) { res.push_back(board); return; }
        for (int c = 0; c < n; ++c) {
            if (col[c] || diag[r - c + n - 1] || anti[r + c]) continue;
            col[c] = diag[r - c + n - 1] = anti[r + c] = true;
            board[r][c] = 'Q';
            place(r + 1);
            board[r][c] = '.';
            col[c] = diag[r - c + n - 1] = anti[r + c] = false;
        }
    }

public:
    vector<vector<string>> solveNQueens(int n_) {
        n = n_;
        col.assign(n, false);
        diag.assign(2 * n - 1, false);
        anti.assign(2 * n - 1, false);
        board.assign(n, string(n, '.'));
        res.clear();
        place(0);
        return res;
    }
};

int main() {
    Solution s;
    {
        auto r = s.solveNQueens(4);
        sort(r.begin(), r.end());
        vector<vector<string>> want{{"..Q.", "Q...", "...Q", ".Q.."}, {".Q..", "...Q", "Q...", "..Q."}};
        sort(want.begin(), want.end());
        assert((r == want));
    }
    assert((s.solveNQueens(1) == vector<vector<string>>{{"Q"}}));  // edge: 1x1
    assert((s.solveNQueens(2).empty()));
    assert((s.solveNQueens(3).empty()));
    assert(s.solveNQueens(8).size() == 92u);
    cout << "0051-n-queens: OK\n";
}
