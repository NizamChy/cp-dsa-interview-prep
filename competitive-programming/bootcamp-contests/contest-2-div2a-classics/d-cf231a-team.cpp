/*
 * Problem : Team (CF 231A)
 * Link    : https://codeforces.com/problemset/problem/231/A
 * Source  : Bootcamp contest 2 (B_C2), problem D
 * Idea    : Count problems where at least two of three friends are sure.
 * Time    : O(n)
 * Tags    : brute force
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,sum=0,a1,a2,a3;
    cin>>a;
    while(a--)
    {
        cin>>a1>>a2>>a3;
        if(a1+a2+a3 >=2 )
        {
            sum++;
        }
    } cout<<sum<<endl;
}
