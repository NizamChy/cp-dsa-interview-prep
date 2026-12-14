/*
 * Problem : Pyramid (Sheet 2 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/O
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Row i prints i stars.
 * Time    : O(n^2)
 * Tags    : patterns, nested loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,j;
    cin>>n;
    for(i=1; i<=n; i++)
    {
        for(j=1; j<=i; j++)
        {
             cout<<"*";
        }
        cout<<endl;
    }

}
