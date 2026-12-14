/*
 * Problem : Min Stack (LeetCode 155)
 * Link    : https://leetcode.com/problems/min-stack/
 * Pattern : Stack (augmented with a running minimum)
 * Level   : Medium
 *
 * Task    : Build a stack that supports push, pop, top and "current minimum", each in O(1).
 * Idea    : Scanning for the minimum is O(n). Instead store, next to each value, the minimum of the
 *           stack at the moment it was pushed: min(value, previous min). Why it works: a stack only
 *           ever removes the newest element, so after a pop the stack is exactly as it was before
 *           that push, and the stored minimum below it is still correct.
 * Time    : O(1) per operation      Space : O(n)
 * Pitfalls: Duplicated minimums (storing pairs handles them; a separate "min stack" must push on
 *           <= not <); INT_MIN / INT_MAX values; pop/top/getMin on an empty stack are not called.
 */
#include <bits/stdc++.h>
using namespace std;

class MinStack {
    vector<pair<int, int>> st;  // (value, minimum of the stack up to and including this value)

public:
    MinStack() {}

    void push(int val) {
        int m = st.empty() ? val : min(val, st.back().second);
        st.push_back({val, m});
    }

    void pop() { st.pop_back(); }

    int top() { return st.back().first; }

    int getMin() { return st.back().second; }
};

int main() {
    {
        MinStack ms;
        ms.push(-2);
        ms.push(0);
        ms.push(-3);
        assert(ms.getMin() == -3);
        ms.pop();
        assert(ms.top() == 0);
        assert(ms.getMin() == -2);
    }
    {
        MinStack ms;  // duplicated minimum
        ms.push(1);
        ms.push(1);
        ms.push(2);
        ms.pop();
        ms.pop();
        assert(ms.getMin() == 1 && ms.top() == 1);
    }
    {
        MinStack ms;  // extremes
        ms.push(INT_MAX);
        ms.push(INT_MIN);
        assert(ms.getMin() == INT_MIN);
        ms.pop();
        assert(ms.getMin() == INT_MAX && ms.top() == INT_MAX);
    }
    cout << "0155-min-stack: OK\n";
}
