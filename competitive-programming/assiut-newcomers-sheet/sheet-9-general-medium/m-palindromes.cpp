/*
 * Problem : !Palindromes (Sheet 9 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/M
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : If all letters are equal every substring is a palindrome (0). Else if S is a palindrome, dropping one end char breaks it (n-1); otherwise n.
 * Time    : O(n)
 * Tags    : strings, palindromes, constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    if (count(s.begin(), s.end(), s[0]) == n) { cout << 0 << '\n'; return 0; }
    string r(s.rbegin(), s.rend());
    cout << (r == s ? n - 1 : n) << '\n';
    return 0;
}
