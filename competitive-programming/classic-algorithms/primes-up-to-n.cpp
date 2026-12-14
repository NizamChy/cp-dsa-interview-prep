/*
 * Problem : Primes up to n (trial division)
 * Link    : -
 * Source  : Algorithm practice (was URI-beginner-sheet/prime.cpp)
 * Idea    : Trial-divide each j <= n up to sqrt(j); a sieve is the faster alternative.
 * Time    : O(n sqrt n)
 * Tags    : primes, number theory
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long x,i,j;
    cin>>x;
    // FIX: the old loop printed every j that does NOT divide x, which is not the primes.
    // Print every j in [2, x] that has no divisor in [2, sqrt(j)].
    for(j=2; j<=x; j++)
    {
        bool prime=true;
        for(i=2; i*i<=j; i++)
        {
            if(j%i==0)
            {
                prime=false;
                break;
            }
        }
        if(prime)
            cout<<j<<" ";
    }
}
