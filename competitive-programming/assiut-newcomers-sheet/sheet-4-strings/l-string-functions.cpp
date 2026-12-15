/*
 * Problem : String Functions (Sheet 4 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/L
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Simulate each query with std::string built-ins (sort, reverse, substr, push_back, pop_back);
 *           l and r are 1-based and swapped if given out of order.
 * Time    : O(Q * N log N)
 * Tags    : strings, implementation, simulation, stl
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    string s;
    cin >> n >> q >> s;
    while (q--) {
        string op;
        cin >> op;
        if (op == "pop_back") {
            s.pop_back();
        } else if (op == "front") {
            cout << s.front() << '\n';
        } else if (op == "back") {
            cout << s.back() << '\n';
        } else if (op == "push_back") {
            char x;
            cin >> x;
            s.push_back(x);
        } else if (op == "print") {
            int pos;
            cin >> pos;
            cout << s[pos - 1] << '\n';
        } else {
            int l, r;
            cin >> l >> r;
            if (l > r) swap(l, r);
            l--;  // [l, r) zero-based
            if (op == "sort") sort(s.begin() + l, s.begin() + r);
            else if (op == "reverse") reverse(s.begin() + l, s.begin() + r);
            else cout << s.substr(l, r - l) << '\n';  // substr
        }
    }
    return 0;
}
