/*
 * Problem : Compare (Sheet 4 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/C
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Print the lexicographically smaller string using operator<.
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string x,y;
    cin>>x>>y;
    if(x<y)
        cout<<x;
    else
        cout<<y;
}

