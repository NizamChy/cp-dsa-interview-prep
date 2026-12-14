/*
 * Problem : Count multiples of 6 (source not identified)
 * Link    : -
 * Source  : Unknown (was URI-beginner-sheet/A.cpp)
 * Idea    : Count the inputs divisible by 6 and their sum.
 * Time    : O(t)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,count=0,t,sum=0,k;
    cin>>t;
    while(t--)
    {
        cin>>n;
    k=n%6;
    if(k==0)
    {
        count++;
        sum=sum+n;
    }
    }
    cout<<count<<" "<<sum<<endl;
}
