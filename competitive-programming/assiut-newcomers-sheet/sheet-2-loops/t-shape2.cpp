/*
 * Problem : Shape2 (Sheet 2 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/T
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Centered pyramid: n-i spaces then 2i-1 stars.
 * Time    : O(n^2)
 * Tags    : patterns, nested loops
 */
///Bismillahir Rahmanir Rahim
// 4
//    *
//  ***
// *****
//*******

#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,row,col;
    cin>>n;
    for(row=1; row<=n; row++)
    {
        for(col=1; col<=n-row; col++)
        {
            cout<<" ";
        }
        for(col=1; col<=2*row-1; col++)
        {
            cout<<"*";
        } cout<<endl;
    }
}
