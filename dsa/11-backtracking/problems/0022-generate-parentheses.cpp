/*
 * Problem : Generate Parentheses (LeetCode 22)
 * Link    : https://leetcode.com/problems/generate-parentheses/
 * Pattern : Backtracking with counters
 * Level   : Medium
 *
 * Task    : List every balanced string made of n opening and n closing parentheses.
 * Idea    : Build the string one character at a time while tracking how many '(' and ')' are
 *           used. Adding '(' is allowed while open < n; adding ')' is allowed only while
 *           close < open, because a prefix with more ')' than '(' can never be repaired. These two
 *           rules accept exactly the prefixes of balanced strings, so every leaf at length 2n is
 *           valid and no time is wasted generating all 2^(2n) strings and filtering them.
 * Time    : O(4^n / sqrt(n)) (the n-th Catalan number of results, each of length 2n)
 * Space   : O(n) recursion
 * Pitfalls: The rule is close < open, not close < n.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void go(int n, int open, int close, string& cur, vector<string>& res) {
        if ((int)cur.size() == 2 * n) { res.push_back(cur); return; }
        if (open < n) {
            cur.push_back('(');
            go(n, open + 1, close, cur, res);
            cur.pop_back();
        }
        if (close < open) {
            cur.push_back(')');
            go(n, open, close + 1, cur, res);
            cur.pop_back();
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> res;
        string cur;
        go(n, 0, 0, cur, res);
        return res;
    }
};

int main() {
    Solution s;
    {
        auto r = s.generateParenthesis(3);
        sort(r.begin(), r.end());
        assert((r == vector<string>{"((()))", "(()())", "(())()", "()(())", "()()()"}));
    }
    assert((s.generateParenthesis(1) == vector<string>{"()"}));  // edge: smallest n
    assert(s.generateParenthesis(4).size() == 14u);             // Catalan(4)
    assert(s.generateParenthesis(8).size() == 1430u);           // Catalan(8)
    cout << "0022-generate-parentheses: OK\n";
}
