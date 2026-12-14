/*
 * Problem : One Prime (Sheet 2 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/H
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Trial division up to sqrt(n); 1 is not prime.
 * Time    : O(sqrt n)
 * Tags    : number theory, primes
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,coun=0;
    cin>>n;
    for(i=2; (long long)i*i<=n; i++) // FIX: trial division only up to sqrt(n) (old loop was O(n))
    {
        if(n%i==0)
        {
            coun++;
            break;
        }
    }
    if(coun==0 && n>=2) // FIX: 1 is not prime
        cout<<"YES";
    else
        cout<<"NO";
}
