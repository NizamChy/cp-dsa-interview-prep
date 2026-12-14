/*
 * Problem : Palindrome Partitioning (LeetCode 131)
 * Link    : https://leetcode.com/problems/palindrome-partitioning/
 * Pattern : Backtracking (cut positions) + DP precomputation
 * Level   : Medium
 *
 * Task    : Split a string into pieces that are all palindromes, listing every such split.
 * Idea    : Decide where the first piece ends: for each end j, if s[start..j] is a palindrome,
 *           take it and recursively split the rest s[j+1..]. Every valid partition is a sequence
 *           of such choices and each sequence gives a different partition, so this enumerates
 *           all of them exactly once. Checking a palindrome naively inside the recursion repeats
 *           work; precompute pal[i][j] = (s[i]==s[j] && pal[i+1][j-1]) in O(n^2) so each check
 *           is O(1).
 * Time    : O(n * 2^n) (up to 2^(n-1) partitions, each copied)      Space : O(n^2) table
 * Pitfalls: Fill pal[][] so pal[i+1][j-1] is ready (i descending). Single characters are
 *           palindromes, so a partition always exists.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<bool>> pal;

    void go(const string& s, int start, vector<string>& path, vector<vector<string>>& res) {
        if (start == (int)s.size()) { res.push_back(path); return; }
        for (int j = start; j < (int)s.size(); ++j) {
            if (!pal[start][j]) continue;
            path.push_back(s.substr(start, j - start + 1));
            go(s, j + 1, path, res);
            path.pop_back();
        }
    }

public:
    vector<vector<string>> partition(string s) {
        int n = (int)s.size();
        pal.assign(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; --i)
            for (int j = i; j < n; ++j)
                pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
        vector<vector<string>> res;
        vector<string> path;
        go(s, 0, path, res);
        return res;
    }
};

int main() {
    Solution s;
    using VVS = vector<vector<string>>;
    auto sortedRes = [](VVS v) { sort(v.begin(), v.end()); return v; };
    assert((sortedRes(s.partition("aab")) == sortedRes(VVS{{"a", "a", "b"}, {"aa", "b"}})));
    assert((s.partition("a") == VVS{{"a"}}));  // edge: one character
    assert((sortedRes(s.partition("efe")) == sortedRes(VVS{{"e", "f", "e"}, {"efe"}})));
    assert(s.partition("aaaa").size() == 8u);  // every cut works: 2^(4-1)
    cout << "0131-palindrome-partitioning: OK\n";
}
