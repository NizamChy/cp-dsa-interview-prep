/*
 * Problem : PUM (Sheet 2 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/V
 * Source  : Assiut newcomers Sheet #2 (was newcomer-sheet-2/S_2_U.cpp; the code itself says Problem V)
 * Idea    : Rows of three numbers stepping by 4, each followed by PUM.
 * Time    : O(n)
 * Tags    : patterns, loops
 */
///Bismillahir Rahmanir Rahim
///Problem V
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,j;
    cin>>n;
    for(i=1; i<=4*n-1; i+=4)
    {
        for(j=i; j<=i+2; j++)
        {
            cout<<j<<" ";
        }
        cout<<"PUM"<<endl;
    }
}
