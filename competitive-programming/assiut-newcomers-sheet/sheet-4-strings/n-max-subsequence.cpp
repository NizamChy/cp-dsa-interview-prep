/*
 * Problem : Max Subsequence (Sheet 4 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/N
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Count blocks of equal adjacent characters (positions where s[i] != s[i+1]).
 * Time    : O(n)
 * Tags    : strings, greedy
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    string s;
    int n,c=0;
    cin>>n;
    cin>>s;
    for(int i=0; i<n; i++)
    {
        if(s[i] != s[i+1])
        {
            c++;
        }
    }
    cout<<c;
}
