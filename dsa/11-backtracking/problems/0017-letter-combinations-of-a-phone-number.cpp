/*
 * Problem : Letter Combinations of a Phone Number (LeetCode 17)
 * Link    : https://leetcode.com/problems/letter-combinations-of-a-phone-number/
 * Pattern : Backtracking (one choice list per position)
 * Level   : Medium
 *
 * Task    : For a string of digits 2-9, list every letter string you could type with an old
 *           phone keypad (each digit maps to 3 or 4 letters).
 * Idea    : Position i of the output must be one of the letters on digit[i], independently of
 *           the other positions, so the answer is the Cartesian product of the letter groups.
 *           Backtracking walks that product: at depth i, try each letter of digit i, recurse to
 *           depth i+1, and record the string at depth n. The recursion depth equals the number of
 *           digits, and each leaf is a distinct combination.
 * Time    : O(4^n * n)      Space : O(n) recursion + output
 * Pitfalls: Empty input must return an empty list, not [""].
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const vector<string> keys{"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    void go(const string& digits, int i, string& cur, vector<string>& res) {
        if (i == (int)digits.size()) { res.push_back(cur); return; }
        for (char ch : keys[digits[i] - '0']) {
            cur.push_back(ch);
            go(digits, i + 1, cur, res);
            cur.pop_back();
        }
    }

public:
    vector<string> letterCombinations(string digits) {
        vector<string> res;
        if (digits.empty()) return res;
        string cur;
        go(digits, 0, cur, res);
        return res;
    }
};

int main() {
    Solution s;
    assert((s.letterCombinations("23") == vector<string>{"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"}));
    assert((s.letterCombinations("").empty()));  // edge: no digits
    assert((s.letterCombinations("2") == vector<string>{"a", "b", "c"}));
    assert(s.letterCombinations("79").size() == 16u);  // 4 * 4
    cout << "0017-letter-combinations-of-a-phone-number: OK\n";
}
