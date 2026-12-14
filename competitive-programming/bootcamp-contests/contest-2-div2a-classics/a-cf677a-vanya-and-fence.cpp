/*
 * Problem : Vanya and Fence (CF 677A)
 * Link    : https://codeforces.com/problemset/problem/677/A
 * Source  : Bootcamp contest 2 (B_C2), problem A
 * Idea    : Width 1 per friend, 2 if taller than the fence.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,c,coun=0,flag=0;
    cin>>a>>b;
    while(a--)
    {
        cin>>c;
        if(c<=b)
        {
            coun++;
        }
        else
        {
            flag+=2;
        }
    }

    cout<<coun+flag<<endl;
}
