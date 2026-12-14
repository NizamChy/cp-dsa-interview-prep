/*
 * Problem : Implement Trie (Prefix Tree) (LeetCode 208)
 * Link    : https://leetcode.com/problems/implement-trie-prefix-tree/
 * Pattern : Tries
 * Level   : Medium
 *
 * Task    : Build a structure over lowercase words that supports insert, exact-word lookup and
 *           "does any stored word begin with this prefix".
 * Idea    : Each node represents one prefix; its 26 child slots are the possible next letters.
 *           Inserting walks/creates one node per character and flags the last node as a word end.
 *           Lookups walk the same path. This works because two words with a common prefix share
 *           the same path for that prefix, so a prefix query only has to find one node, and its
 *           cost depends on the query length, never on how many words are stored. A hash set of
 *           words answers search in O(L) too, but startsWith would need to scan every word.
 * Time    : O(L) per operation      Space : O(total characters * 26) pointers worst case
 * Pitfalls: search("app") after inserting only "apple" must be false: the end flag matters.
 *           startsWith only needs the path to exist.
 */
#include <bits/stdc++.h>
using namespace std;

class Trie {
    struct Node {
        array<Node*, 26> child{};  // value-initialised to nullptr
        bool isEnd = false;
    };
    Node* root;

    Node* walk(const string& s) const {  // node for prefix s, or nullptr
        Node* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }

public:
    Trie() : root(new Node()) {}

    void insert(string word) {
        Node* cur = root;
        for (char c : word) {
            int i = c - 'a';
            if (!cur->child[i]) cur->child[i] = new Node();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        Node* n = walk(word);
        return n && n->isEnd;
    }

    bool startsWith(string prefix) { return walk(prefix) != nullptr; }
};

int main() {
    {
        Trie t;
        t.insert("apple");
        assert(t.search("apple") == true);
        assert(t.search("app") == false);      // prefix only, not a word
        assert(t.startsWith("app") == true);
        t.insert("app");
        assert(t.search("app") == true);
    }
    {
        Trie t;                                 // edge: empty trie
        assert(t.search("a") == false);
        assert(t.startsWith("a") == false);
    }
    {
        Trie t;
        t.insert("abc");
        assert(t.search("abcd") == false);     // longer than any stored word
        assert(t.startsWith("abc") == true);   // a full word is its own prefix
        assert(t.startsWith("abd") == false);
    }
    cout << "0208-implement-trie-prefix-tree: OK\n";
}
