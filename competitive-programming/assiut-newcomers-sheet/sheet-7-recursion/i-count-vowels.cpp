/*
 * Problem : Count Vowels (Sheet 7 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/I
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : count(i) = (s[i] is a vowel) + count(i+1); compare against lowercase so capitals count too.
 * Time    : O(|S|)
 * Tags    : recursion, strings
 */
#include <bits/stdc++.h>
using namespace std;

string s;

int count_vowels(int i) {
    if (i == (int)s.size()) return 0;
    char c = tolower(s[i]);
    bool v = c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    return v + count_vowels(i + 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    getline(cin, s);   // the string may contain spaces
    cout << count_vowels(0) << '\n';
}
