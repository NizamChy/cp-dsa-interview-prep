/*
 * Problem : Beautiful Matrix (CF 263A)
 * Link    : https://codeforces.com/problemset/problem/263/A
 * Source  : Bootcamp contest 2 (B_C2), problem E
 * Idea    : Manhattan distance from the 1 to the centre (3,3).
 * Time    : O(1)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,i,j;
    for(i=1; i<=5; i++)
    {
        for(j=1; j<=5; j++)
        {
            cin>>a;
            if(a==1)
                cout<<abs(i-3)+abs(j-3)<<endl;
        }
    }
}
