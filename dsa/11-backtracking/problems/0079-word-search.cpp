/*
 * Problem : Word Search (LeetCode 79)
 * Link    : https://leetcode.com/problems/word-search/
 * Pattern : Backtracking on a grid
 * Level   : Medium
 *
 * Task    : Decide whether a word can be traced through edge-adjacent cells of a letter grid,
 *           using each cell at most once.
 * Idea    : Try every cell as the start. From a cell matching word[i], mark it as used (overwrite
 *           with '#'), try the four neighbours for word[i+1], then restore the letter. Restoring
 *           is what makes backtracking correct: a cell that was a dead end on one path must be
 *           available again for a different path. A mismatch cuts the branch immediately.
 *           Cheap pre-checks: if the grid has fewer copies of some letter than the word needs,
 *           answer false; and start from whichever end of the word has the rarer letter.
 * Time    : O(R * C * 3^L) (each step has at most 3 new directions)      Space : O(L) recursion
 * Pitfalls: Restore the cell on every return path. Check bounds before reading the cell.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int R = 0, C = 0;

    bool dfs(vector<vector<char>>& b, const string& w, int i, int r, int c) {
        if (i == (int)w.size()) return true;
        if (r < 0 || r >= R || c < 0 || c >= C || b[r][c] != w[i]) return false;
        char saved = b[r][c];
        b[r][c] = '#';  // mark as used on this path
        bool found = dfs(b, w, i + 1, r + 1, c) || dfs(b, w, i + 1, r - 1, c) ||
                     dfs(b, w, i + 1, r, c + 1) || dfs(b, w, i + 1, r, c - 1);
        b[r][c] = saved;  // un-choose
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        R = (int)board.size();
        C = R ? (int)board[0].size() : 0;
        // Pruning: the grid must contain enough of every letter.
        unordered_map<char, int> have;
        for (auto& row : board)
            for (char ch : row) have[ch]++;
        unordered_map<char, int> need;
        for (char ch : word)
            if (++need[ch] > have[ch]) return false;
        // Start from the rarer end to cut the search tree early.
        if (!word.empty() && have[word.front()] > have[word.back()]) reverse(word.begin(), word.end());
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                if (dfs(board, word, 0, r, c)) return true;
        return false;
    }
};

vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& s : rows) g.emplace_back(s.begin(), s.end());
    return g;
}

int main() {
    Solution s;
    auto b = grid({"ABCE", "SFCS", "ADEE"});
    assert(s.exist(b, "ABCCED") == true);
    assert(s.exist(b, "SEE") == true);
    assert(s.exist(b, "ABCB") == false);  // would reuse B
    assert((b == grid({"ABCE", "SFCS", "ADEE"})));  // board restored
    auto one = grid({"a"});
    assert(s.exist(one, "a") == true);    // edge: 1x1
    assert(s.exist(one, "aa") == false);
    auto snake = grid({"ab", "dc"});
    assert(s.exist(snake, "abcd") == true);
    cout << "0079-word-search: OK\n";
}
