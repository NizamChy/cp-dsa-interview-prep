/*
 * Problem : Palindrome (Sheet 4 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/I
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Compare the string with its reverse.
 * Time    : O(|S|)
 * Tags    : strings, palindrome
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string r(s.rbegin(), s.rend());
    cout << (s == r ? "YES" : "NO") << '\n';
    return 0;
}
