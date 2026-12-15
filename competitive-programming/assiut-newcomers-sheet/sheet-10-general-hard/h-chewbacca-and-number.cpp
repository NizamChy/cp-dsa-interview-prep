/*
 * Problem : Chewbacca and Number (Sheet 10 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/H
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Digits are independent: replace each digit d by min(d, 9 - d), except a leading 9
 *           which must stay 9 (inverting it would create a leading zero).
 * Time    : O(digits)
 * Tags    : greedy, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string x;
    cin >> x;
    for (int i = 0; i < (int)x.size(); i++) {
        int d = x[i] - '0';
        int inv = 9 - d;
        if (inv < d && !(i == 0 && inv == 0)) x[i] = char('0' + inv);
    }
    cout << x << '\n';
    return 0;
}
