/*
 * Problem : Summation (Sheet 3 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/A
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Absolute value of the total sum, in long long.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int t,n,sum=0;

    cin>>t;
    while(t--)
    {
        cin>>n;
        sum=sum+n;
    }
    cout<<abs(sum);

}
