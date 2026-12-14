/*
 * Problem : Word Capitalization (CF 281A)
 * Link    : https://codeforces.com/problemset/problem/281/A
 * Source  : Codeforces problemset
 * Idea    : Uppercase the first character.
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin>>s;
    s[0] = toupper(s[0]);
    cout<<s;
}
