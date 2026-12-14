/*
 * Problem : Design Add and Search Words Data Structure (LeetCode 211)
 * Link    : https://leetcode.com/problems/design-add-and-search-words-data-structure/
 * Pattern : Tries + DFS
 * Level   : Medium
 *
 * Task    : Store words and answer whole-word queries where '.' may stand for any single letter.
 * Idea    : Plain trie for insertion. Searching walks the trie letter by letter; on a normal
 *           letter there is only one child to follow, and on '.' we must try every existing
 *           child (DFS), succeeding if any branch reaches a word end exactly when the pattern
 *           ends. This is correct because the trie lists, at each depth, exactly the letters
 *           that some stored word has after this prefix, so trying all children is the same as
 *           trying all words, but shared prefixes are explored only once.
 * Time    : add O(L); search O(L) without dots, O(26^d * L) worst case with d dots
 * Space   : O(total characters)
 * Pitfalls: Match the full length (".." must not match "bad"). Check isEnd at the end.
 */
#include <bits/stdc++.h>
using namespace std;

class WordDictionary {
    struct Node {
        array<Node*, 26> child{};
        bool isEnd = false;
    };
    Node* root;

    bool dfs(const string& w, size_t i, Node* n) const {
        if (i == w.size()) return n->isEnd;
        if (w[i] != '.') {
            Node* c = n->child[w[i] - 'a'];
            return c && dfs(w, i + 1, c);
        }
        for (Node* c : n->child)
            if (c && dfs(w, i + 1, c)) return true;
        return false;
    }

public:
    WordDictionary() : root(new Node()) {}

    void addWord(string word) {
        Node* cur = root;
        for (char ch : word) {
            int i = ch - 'a';
            if (!cur->child[i]) cur->child[i] = new Node();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }

    bool search(string word) { return dfs(word, 0, root); }
};

int main() {
    {
        WordDictionary d;
        d.addWord("bad");
        d.addWord("dad");
        d.addWord("mad");
        assert(d.search("pad") == false);
        assert(d.search("bad") == true);
        assert(d.search(".ad") == true);
        assert(d.search("b..") == true);
        assert(d.search("...") == true);
        assert(d.search("..") == false);     // too short
        assert(d.search("....") == false);   // too long
    }
    {
        WordDictionary d;                     // edge: nothing stored
        assert(d.search(".") == false);
        d.addWord("a");
        assert(d.search(".") == true);
    }
    {
        WordDictionary d;
        d.addWord("ab");
        d.addWord("abc");
        assert(d.search("a.") == true);
        assert(d.search("a.c") == true);
        assert(d.search(".b.d") == false);
    }
    cout << "0211-design-add-and-search-words-data-structure: OK\n";
}
