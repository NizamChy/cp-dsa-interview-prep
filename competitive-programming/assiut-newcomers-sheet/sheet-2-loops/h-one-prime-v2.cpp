/*
 * Problem : One Prime (Sheet 2 H), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/H
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/G.cpp)
 * Idea    : Trial division up to sqrt(x); 0 and 1 are not prime.
 * Time    : O(sqrt n)
 * Tags    : number theory, primes
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long x,i,prime=0;
    cin>>x;
    for(i=2; i*i<=x; i++) // FIX: was i<sqrt(x), which skipped the root, so 4, 9, 25... were reported prime
    {
        if(x%i==0)
            prime=1;
    }
    if(prime==0 && x>=2) // FIX: 0 and 1 are not prime
        cout<<"YES"<<endl;
    else
        cout<<"NO"<<endl;
}
