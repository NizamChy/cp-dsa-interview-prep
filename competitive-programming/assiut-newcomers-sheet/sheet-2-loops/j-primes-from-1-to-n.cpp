/*
 * Problem : Primes from 1 to n (Sheet 2 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/J
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Trial division for every i <= n (a sieve would be O(n log log n)).
 * Time    : O(n^2) worst
 * Tags    : primes, nested loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int i,j,k,n;
    cin>>n;
    for(i=2; i<=n; i++)
    {
        k=0;
        for(j=2; j<i; j++)
        {
            if(i%j==0)
            {
                k=1;
                break;
            }
        }
        if(k==0)
            cout<<i<<" ";
    }
}
