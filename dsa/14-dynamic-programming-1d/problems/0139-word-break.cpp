/*
 * Problem : Word Break (LeetCode 139)
 * Link    : https://leetcode.com/problems/word-break/
 * Pattern : Dynamic Programming (1D)
 * Level   : Medium
 *
 * Task    : Decide whether a string can be cut into pieces that are all dictionary words (reuse allowed).
 * Idea    : ok(i) = the prefix of length i can be segmented. ok(0) = true; ok(i) is true if some j < i has
 *           ok(j) and s[j..i) in the dictionary. Only try j with i - j <= longest word length.
 *           Plain backtracking is exponential on inputs like "aaaa...ab" with {"a","aa","aaa"}.
 * Time    : O(n * L * L) with L = max word length (substring + hash)      Space : O(n + dict)
 * Pitfalls: Put the words in a hash set; scanning the dictionary for every (j, i) is slower.
 *           Follow-up LC 140 (return all sentences) needs memoised DFS and can be exponential in output.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int maxLen = 0;
        for (const string& w : wordDict) maxLen = max(maxLen, (int)w.size());
        int n = s.size();
        vector<bool> ok(n + 1, false);
        ok[0] = true;
        for (int i = 1; i <= n; ++i)
            for (int j = max(0, i - maxLen); j < i && !ok[i]; ++j)
                if (ok[j] && dict.count(s.substr(j, i - j))) ok[i] = true;
        return ok[n];
    }
};

int main() {
    Solution s;
    { vector<string> d{"leet", "code"}; assert(s.wordBreak("leetcode", d)); }
    { vector<string> d{"apple", "pen"}; assert(s.wordBreak("applepenapple", d)); }  // reuse a word
    { vector<string> d{"cats", "dog", "sand", "and", "cat"}; assert(!s.wordBreak("catsandog", d)); }
    { vector<string> d{"b"}; assert(!s.wordBreak("a", d)); }                         // edge: one char, no match
    { vector<string> d{"a", "aa", "aaa"}; assert(!s.wordBreak(string(60, 'a') + "b", d)); }  // backtracking killer
    cout << "0139-word-break: OK\n";
}
