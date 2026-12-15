/*
 * Problem : Palindromes Replace (Sheet 8 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/A
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Walk mirrored pairs (i, n-1-i). Two letters that differ -> impossible; one '?' copies
 *           the other letter; two '?' become 'a' (smallest).
 * Time    : O(n)
 * Tags    : strings, greedy, palindrome
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    for (int i = 0, j = n - 1; i <= j; i++, j--) {
        if (s[i] == '?' && s[j] == '?') s[i] = s[j] = 'a';
        else if (s[i] == '?') s[i] = s[j];
        else if (s[j] == '?') s[j] = s[i];
        else if (s[i] != s[j]) {
            cout << -1 << '\n';
            return 0;
        }
    }
    cout << s << '\n';
    return 0;
}
