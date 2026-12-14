/*
 * Problem : Let's use Getline (Sheet 4 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/B
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : getline the whole line and print up to the first backslash.
 * Time    : O(n)
 * Tags    : strings, getline
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    getline(cin,s);
    for(int i=0; i<s.size(); i++)
    {
        if(s[i] != '\\')
            cout<<s[i];
        else
        {
            break;
        }
    }
}
