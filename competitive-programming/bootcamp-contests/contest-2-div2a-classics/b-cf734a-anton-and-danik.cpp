/*
 * Problem : Anton and Danik (CF 734A)
 * Link    : https://codeforces.com/problemset/problem/734/A
 * Source  : Bootcamp contest 2 (B_C2), problem B
 * Idea    : Count A vs D wins.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,Anton=0, Danik=0;
    char c;
    cin>>a;
    while(a--)
    {
        cin>>c;
        if(c=='A')
        {
            Anton++;
        }
        else
        {
            Danik++;
        }
    }
    if(Anton>Danik)
    {
        cout<<"Anton"<<endl;
    }
    else if(Anton<Danik)
    {
        cout<<"Danik"<<endl;
    }
    else
        cout<<"Friendship"<<endl;
}
