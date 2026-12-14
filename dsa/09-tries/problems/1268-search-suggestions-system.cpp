/*
 * Problem : Search Suggestions System (LeetCode 1268)
 * Link    : https://leetcode.com/problems/search-suggestions-system/
 * Pattern : Tries (or sorting + binary search)
 * Level   : Medium
 *
 * Task    : As each character of a search word is typed, list up to three product names
 *           (alphabetically smallest) that start with the text typed so far.
 * Idea    : Sort the products first, then insert them into a trie in that order and let every
 *           node remember the first three words that pass through it. Because insertion is in
 *           sorted order, the first three words to reach a node ARE the three smallest with that
 *           prefix, so each answer is ready-made. Typing then just walks one node per character;
 *           once the walk falls off the trie, all later answers are empty.
 *           Alternative without a trie: in the sorted array, words with a given prefix form a
 *           contiguous block, so lower_bound(prefix) and check the next three. Same complexity
 *           class, less memory; the trie wins when the product list is fixed and queries are many.
 * Time    : O(S log n + S) where S = total characters      Space : O(S) trie nodes
 * Pitfalls: Output one list per typed character, including empty lists after a mismatch.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Node {
        array<Node*, 26> child{};
        vector<string> top;  // up to 3 smallest words with this prefix
    };

public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        Node* root = new Node();
        for (const string& p : products) {
            Node* cur = root;
            for (char ch : p) {
                int i = ch - 'a';
                if (!cur->child[i]) cur->child[i] = new Node();
                cur = cur->child[i];
                if (cur->top.size() < 3) cur->top.push_back(p);
            }
        }
        vector<vector<string>> res;
        Node* cur = root;
        for (char ch : searchWord) {
            if (cur) cur = cur->child[ch - 'a'];
            res.push_back(cur ? cur->top : vector<string>{});
        }
        return res;
    }
};

int main() {
    Solution s;
    {
        vector<string> p{"mobile", "mouse", "moneypot", "monitor", "mousepad"};
        vector<vector<string>> want{
            {"mobile", "moneypot", "monitor"}, {"mobile", "moneypot", "monitor"},
            {"mouse", "mousepad"}, {"mouse", "mousepad"}, {"mouse", "mousepad"}};
        assert((s.suggestedProducts(p, "mouse") == want));
    }
    {
        vector<string> p{"havana"};
        assert((s.suggestedProducts(p, "havana") == vector<vector<string>>(6, {"havana"})));
    }
    {
        vector<string> p{"havana"};  // edge: no match from the first letter
        assert((s.suggestedProducts(p, "tatiana") == vector<vector<string>>(7)));
    }
    {
        vector<string> p{"bags", "baggage", "banner", "box", "cloths"};
        vector<vector<string>> want{
            {"baggage", "bags", "banner"}, {"baggage", "bags", "banner"}, {"baggage", "bags"}, {"bags"}};
        assert((s.suggestedProducts(p, "bags") == want));
    }
    cout << "1268-search-suggestions-system: OK\n";
}
