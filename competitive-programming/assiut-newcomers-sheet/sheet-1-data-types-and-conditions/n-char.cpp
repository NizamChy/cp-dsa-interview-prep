/*
 * Problem : Char (Sheet 1 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/N
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Flip the case of one letter with +/- 32.
 * Time    : O(1)
 * Tags    : ascii
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char ch[2] = {0, 0}; // FIX: ch[1] must be the string terminator for cout<<ch
    int i;
    i=0;
    cin>>ch[0]; // FIX: gets() was removed from C++ (C++14); read the single character with cin

    if(ch[i]>=65  &&  ch[i]<=90)
    {
        ch[i]=ch[i]+32;
        cout<<ch;
    }

    else if(ch[i]>=97  &&  ch[i]<=122)
    {
        ch[i]=ch[i]-32;
        cout<<ch;
    }

}
