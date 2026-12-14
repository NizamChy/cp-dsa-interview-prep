/*
 * Problem : Word Search II (LeetCode 212)
 * Link    : https://leetcode.com/problems/word-search-ii/
 * Pattern : Tries + grid backtracking
 * Level   : Hard
 *
 * Task    : Given a letter grid and a word list, return every word that can be traced through
 *           horizontally/vertically adjacent cells without reusing a cell.
 * Idea    : Running Word Search I once per word repeats the same grid walks for words that share
 *           prefixes. Put all words in a trie and do ONE backtracking DFS from every cell, moving
 *           down the trie as we move through the grid. Why it is correct and fast: a grid path is
 *           worth extending only if its letters are a prefix of some word, and the trie tells us
 *           that in O(1) per step, so dead paths are cut immediately. When we reach a node that
 *           ends a word we record it and clear it (no duplicates). Pruning: a node whose subtree
 *           has no words left can be detached so later searches skip it.
 * Time    : O(R * C * 4 * 3^(L-1)) worst case, L = max word length      Space : O(total chars)
 * Pitfalls: Mark the cell as used during the DFS and restore it afterwards. Report each word
 *           once even if it can be traced twice.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Node {
        array<Node*, 26> child{};
        string word;  // non-empty iff a not-yet-reported word ends here
        int live = 0; // number of unreported words in this subtree (for pruning)
    };

    int R = 0, C = 0;

    void dfs(vector<vector<char>>& b, int r, int c, Node* parent, vector<string>& out) {
        char ch = b[r][c];
        if (ch == '#') return;  // already on the current path
        Node* node = parent->child[ch - 'a'];
        if (!node || node->live == 0) return;
        int found = 0;
        if (!node->word.empty()) {
            out.push_back(node->word);
            node->word.clear();
            found = 1;
        }
        b[r][c] = '#';
        static const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int before = (int)out.size();
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C) dfs(b, nr, nc, node, out);
        }
        b[r][c] = ch;
        int foundBelow = (int)out.size() - before;
        node->live -= found + foundBelow;  // words reported in this subtree are gone
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        Node* root = new Node();
        for (const string& w : words) {
            Node* cur = root;
            cur->live++;
            for (char ch : w) {
                int i = ch - 'a';
                if (!cur->child[i]) cur->child[i] = new Node();
                cur = cur->child[i];
                cur->live++;
            }
            if (!cur->word.empty()) {  // duplicate word in the input: undo the counts
                Node* u = root;
                u->live--;
                for (char ch : w) { u = u->child[ch - 'a']; u->live--; }
            }
            cur->word = w;
        }
        R = (int)board.size();
        C = R ? (int)board[0].size() : 0;
        vector<string> out;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) dfs(board, r, c, root, out);
        return out;
    }
};

vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& s : rows) g.emplace_back(s.begin(), s.end());
    return g;
}

vector<string> sorted(vector<string> v) {
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    {
        auto b = grid({"oaan", "etae", "ihkr", "iflv"});
        vector<string> w{"oath", "pea", "eat", "rain"};
        assert((sorted(s.findWords(b, w)) == vector<string>{"eat", "oath"}));
        assert((b == grid({"oaan", "etae", "ihkr", "iflv"})));  // board restored
    }
    {
        auto b = grid({"ab", "cd"});
        vector<string> w{"abcb"};
        assert((s.findWords(b, w).empty()));
    }
    {
        auto b = grid({"a"});  // edge: 1x1 board
        vector<string> w{"a", "aa"};
        assert((s.findWords(b, w) == vector<string>{"a"}));
    }
    {
        auto b = grid({"aa"});  // "aaa" would need to reuse a cell
        vector<string> w{"aaa", "aa", "a"};
        assert((sorted(s.findWords(b, w)) == vector<string>{"a", "aa"}));
    }
    {
        auto b = grid({"ab", "ba"});  // "ab" can be traced several ways; report it once
        vector<string> w{"ab", "aba", "abab"};
        assert((sorted(s.findWords(b, w)) == vector<string>{"ab", "aba", "abab"}));
    }
    cout << "0212-word-search-ii: OK\n";
}
