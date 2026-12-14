/*
 * Problem : Decode String (LeetCode 394)
 * Link    : https://leetcode.com/problems/decode-string/
 * Pattern : Stack (nested structure)
 * Level   : Medium
 *
 * Task    : Expand an encoded string where k[text] means "text repeated k times"; brackets can nest.
 * Idea    : Nesting means the innermost bracket must be finished first, and when it closes we return
 *           to the text we were building just outside it: a stack of "where I was". On '[' push the
 *           text built so far and the repeat count, then start fresh. On ']' pop them and set
 *           text = saved + current repeated k times. Digits accumulate into k (counts can be > 9).
 *           The same thing can be written recursively; the stack is the explicit call stack.
 * Time    : O(output length)      Space : O(output length)
 * Pitfalls: Multi-digit counts ("10[a]"); letters after a closing bracket ("2[a]bc"); letters before
 *           any bracket; no brackets at all.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string decodeString(string s) {
        vector<pair<string, int>> st;  // (text before the '[', repeat count)
        string cur;
        int k = 0;
        for (char c : s) {
            if (isdigit((unsigned char)c)) {
                k = k * 10 + (c - '0');
            } else if (c == '[') {
                st.push_back({cur, k});
                cur.clear();
                k = 0;
            } else if (c == ']') {
                auto [prefix, times] = st.back();
                st.pop_back();
                string repeated;
                repeated.reserve(cur.size() * times);
                for (int i = 0; i < times; i++) repeated += cur;
                cur = prefix + repeated;
            } else {
                cur += c;
            }
        }
        return cur;
    }
};

int main() {
    Solution s;
    assert(s.decodeString("3[a]2[bc]") == "aaabcbc");
    assert(s.decodeString("3[a2[c]]") == "accaccacc");                 // nested
    assert(s.decodeString("2[abc]3[cd]ef") == "abcabccdcdcdef");
    assert(s.decodeString("abc") == "abc");                            // edge: nothing encoded
    assert(s.decodeString("10[a]") == string(10, 'a'));                // multi-digit count
    assert(s.decodeString("x2[y]z") == "xyyz");
    cout << "0394-decode-string: OK\n";
}
