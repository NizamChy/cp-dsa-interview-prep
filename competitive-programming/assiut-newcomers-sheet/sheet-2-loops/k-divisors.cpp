/*
 * Problem : Divisors (Sheet 2 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/K
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Print every i in [1, n] with n % i == 0.
 * Time    : O(n)
 * Tags    : number theory
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i;
    cin>>n;
    for(i=1; i<=n; i++)
    {
        if(n%i==0)
        {
            cout<<i<<endl;
        }
    }
}
