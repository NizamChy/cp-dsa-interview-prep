/*
 * Problem : Shape1 (Sheet 2 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/P
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Row i (from n down to 1) prints i stars.
 * Time    : O(n^2)
 * Tags    : patterns, nested loops
 */
///Bismillahir Rahmanir Rahim
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int i,j,n;
    cin>>n;
    for(i=n; i>=1; i--)//ekhanei change ta hobe
    {
        for(j=1; j<=i; j++)
        {
            cout<<"*";
        }cout<<endl;
    }
}
