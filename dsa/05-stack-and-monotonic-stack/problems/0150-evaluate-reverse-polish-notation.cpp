/*
 * Problem : Evaluate Reverse Polish Notation (LeetCode 150)
 * Link    : https://leetcode.com/problems/evaluate-reverse-polish-notation/
 * Pattern : Stack
 * Level   : Medium
 *
 * Task    : Compute the value of an arithmetic expression written in postfix order (operators come
 *           after their two operands); division truncates toward zero.
 * Idea    : In postfix, an operator always applies to the two most recent unused values, so keep
 *           values on a stack: numbers are pushed, an operator pops b (top) then a, and pushes a op b.
 *           No parentheses or precedence rules are needed because the order is already explicit.
 *           A valid expression leaves exactly one value.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Operand order for - and / (a - b, not b - a); "-11" is a number, not an operator, so test
 *           the whole token; C++ integer division already truncates toward zero; use long long for
 *           intermediate products.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<long long> st;
        for (const string& t : tokens) {
            if (t == "+" || t == "-" || t == "*" || t == "/") {
                long long b = st.back(); st.pop_back();
                long long a = st.back(); st.pop_back();
                if (t == "+") st.push_back(a + b);
                else if (t == "-") st.push_back(a - b);
                else if (t == "*") st.push_back(a * b);
                else st.push_back(a / b);
            } else {
                st.push_back(stoll(t));
            }
        }
        return (int)st.back();
    }
};

int main() {
    Solution s;
    { vector<string> t{"2", "1", "+", "3", "*"}; assert(s.evalRPN(t) == 9); }
    { vector<string> t{"4", "13", "5", "/", "+"}; assert(s.evalRPN(t) == 6); }
    { vector<string> t{"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}; assert(s.evalRPN(t) == 22); }
    { vector<string> t{"42"}; assert(s.evalRPN(t) == 42); }                 // edge: just a number
    { vector<string> t{"7", "-2", "/"}; assert(s.evalRPN(t) == -3); }        // truncate toward zero
    { vector<string> t{"3", "5", "-"}; assert(s.evalRPN(t) == -2); }         // a - b order
    cout << "0150-evaluate-reverse-polish-notation: OK\n";
}
