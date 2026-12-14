/*
 * Problem : Bootcamp contest R_BC, problem A (original problem not identified)
 * Link    : -
 * Source  : Bootcamp contest (R_BC), problem A
 * Idea    : Prints (sum of the t numbers) mod t.
 * Time    : O(t)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long t,n;
    long long sum=0; // FIX: summing long long inputs into an int overflowed
    cin>>t;
    for(int i=0; i<t; i++)
    {
        cin>>n;
        sum=sum+n;
    }
    cout<<sum%t;
}
