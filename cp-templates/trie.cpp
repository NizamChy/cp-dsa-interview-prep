/*
 * Template : Trie for lowercase strings (insert / erase / count word / count prefix) + binary trie for max XOR
 *
 * Usage    : Trie t;  t.insert("apple");  t.countWord("apple");  t.countPrefix("app");  t.erase("apple");
 *            XorTrie x;  x.insert(v);  x.erase(v);  x.maxXor(q);   // max over stored v of (q ^ v); needs non-empty
 * When     : Implement Trie (LeetCode 208), Word Search II (212), autocomplete / prefix counting,
 *            Maximum XOR of Two Numbers (421), Maximum XOR With an Element From Array (1707, offline).
 * Complexity: O(L) per string operation (L = length), O(B) = O(30) per XorTrie operation.
 *            Memory: O(total characters * 26) ints for the array-of-children trie.
 * Pitfalls : Nodes are stored in a vector and referred to by index: never keep a reference to t[u]
 *            across an emplace_back (reallocation invalidates it).
 */
#include <bits/stdc++.h>
using namespace std;

struct Trie {
    struct Node {
        array<int, 26> child;
        int pass = 0;  // number of stored words going through this node
        int ends = 0;  // number of stored words ending here
        Node() { child.fill(-1); }
    };
    vector<Node> t;
    Trie() : t(1) {}

    void insert(const string& s) {
        int u = 0;
        t[u].pass++;
        for (char ch : s) {
            int c = ch - 'a';
            if (t[u].child[c] == -1) {
                int id = (int)t.size();
                t.emplace_back();
                t[u].child[c] = id;
            }
            u = t[u].child[c];
            t[u].pass++;
        }
        t[u].ends++;
    }
    int walk(const string& s) const {  // node index for prefix s, or -1
        int u = 0;
        for (char ch : s) {
            u = t[u].child[ch - 'a'];
            if (u == -1 || t[u].pass == 0) return -1;
        }
        return u;
    }
    int countWord(const string& s) const {
        int u = walk(s);
        return u == -1 ? 0 : t[u].ends;
    }
    int countPrefix(const string& s) const {
        int u = walk(s);
        return u == -1 ? 0 : t[u].pass;
    }
    bool erase(const string& s) {  // removes one copy; false if s is not stored
        if (countWord(s) == 0) return false;
        int u = 0;
        t[u].pass--;
        for (char ch : s) {
            u = t[u].child[ch - 'a'];
            t[u].pass--;
        }
        t[u].ends--;
        return true;
    }
};

struct XorTrie {
    static const int B = 30;  // values in [0, 2^30)
    vector<array<int, 2>> ch;
    vector<int> cnt;
    XorTrie() {
        ch.push_back(array<int, 2>{-1, -1});
        cnt.push_back(0);
    }
    void add(int x, int d) {
        int u = 0;
        cnt[u] += d;
        for (int b = B - 1; b >= 0; b--) {
            int bit = x >> b & 1;
            if (ch[u][bit] == -1) {
                ch[u][bit] = (int)ch.size();
                ch.push_back(array<int, 2>{-1, -1});
                cnt.push_back(0);
            }
            u = ch[u][bit];
            cnt[u] += d;
        }
    }
    void insert(int x) { add(x, 1); }
    void erase(int x) { add(x, -1); }  // x must be present
    bool empty() const { return cnt[0] == 0; }
    int maxXor(int x) const {
        int u = 0, res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;
            int v = ch[u][want];
            if (v != -1 && cnt[v] > 0) {
                res |= 1 << b;
                u = v;
            } else {
                u = ch[u][want ^ 1];
            }
        }
        return res;
    }
};

int main() {
    // Hand tests
    {
        Trie t;
        t.insert("apple");
        t.insert("app");
        t.insert("apple");
        assert(t.countWord("apple") == 2 && t.countWord("app") == 1 && t.countWord("ap") == 0);
        assert(t.countPrefix("ap") == 3 && t.countPrefix("appl") == 2 && t.countPrefix("b") == 0);
        assert(t.countPrefix("") == 3);
        assert(t.erase("apple") && t.countWord("apple") == 1);
        assert(!t.erase("banana"));
        assert(t.erase("apple") && t.countPrefix("appl") == 0 && t.countWord("app") == 1);
    }
    {
        XorTrie x;
        for (int v : {3, 10, 5, 25, 2, 8}) x.insert(v);
        assert(x.maxXor(5) == 28);  // 5 ^ 25 (LeetCode 421 example answer)
        x.erase(25);
        assert(x.maxXor(5) == 15);  // 5 ^ 10
    }
    // Random tests against a multiset
    mt19937 rng(4711);
    {
        Trie t;
        multiset<string> ms;
        auto randWord = [&]() {
            string s;
            int len = rng() % 4;  // includes the empty word
            for (int i = 0; i < len; i++) s += char('a' + rng() % 3);
            return s;
        };
        for (int op = 0; op < 3000; op++) {
            string w = randWord();
            int type = rng() % 3;
            if (type == 0) {
                t.insert(w);
                ms.insert(w);
            } else if (type == 1) {
                bool had = ms.count(w) > 0;
                assert(t.erase(w) == had);
                if (had) ms.erase(ms.find(w));
            }
            string p = randWord();
            int words = 0, pref = 0;
            for (const string& s : ms) {
                words += s == p;
                pref += s.compare(0, p.size(), p) == 0;
            }
            assert(t.countWord(p) == words);
            assert(t.countPrefix(p) == pref);
        }
    }
    {
        XorTrie x;
        multiset<int> ms;
        for (int op = 0; op < 3000; op++) {
            int v = rng() % (1 << 20);
            if (ms.empty() || rng() % 3 != 0) {
                x.insert(v);
                ms.insert(v);
            } else {
                auto it = ms.begin();
                advance(it, (int)(rng() % ms.size()));
                x.erase(*it);
                ms.erase(it);
            }
            if (ms.empty()) {
                assert(x.empty());
                continue;
            }
            int q = rng() % (1 << 20), best = 0;
            for (int y : ms) best = max(best, q ^ y);
            assert(x.maxXor(q) == best);
        }
    }
    cout << "trie: OK\n";
    return 0;
}
