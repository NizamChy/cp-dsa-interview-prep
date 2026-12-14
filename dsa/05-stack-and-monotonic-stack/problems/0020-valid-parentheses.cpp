/*
 * Problem : Valid Parentheses (LeetCode 20)
 * Link    : https://leetcode.com/problems/valid-parentheses/
 * Pattern : Stack
 * Level   : Easy
 *
 * Task    : A string uses only ()[]{}; decide whether every bracket is closed by the same type, in
 *           the correct nesting order.
 * Idea    : The most recently opened bracket must be the first one closed: last in, first out, which
 *           is exactly a stack. Push each opener; on a closer, the top must be its partner, then pop.
 *           At the end the stack must be empty. A counter alone fails for mixed types ("([)]").
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Closer with an empty stack (")"), leftovers at the end ("(("), wrong order "([)]"),
 *           odd length can be rejected immediately.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        if (s.size() % 2 == 1) return false;
        stack<char> st;
        for (char c : s) {
            if (c == '(') st.push(')');          // push the closer we now expect
            else if (c == '[') st.push(']');
            else if (c == '{') st.push('}');
            else {
                if (st.empty() || st.top() != c) return false;
                st.pop();
            }
        }
        return st.empty();
    }
};

int main() {
    Solution s;
    assert(s.isValid("()"));
    assert(s.isValid("()[]{}"));
    assert(!s.isValid("(]"));
    assert(!s.isValid("([)]"));      // right types, wrong order
    assert(s.isValid("{[]}"));
    assert(!s.isValid("]"));         // edge: closer first
    assert(!s.isValid("(("));        // edge: never closed
    assert(s.isValid(""));
    cout << "0020-valid-parentheses: OK\n";
}
