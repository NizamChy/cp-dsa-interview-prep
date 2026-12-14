/*
 * Problem : Multiplication 2 (ABC169 B)
 * Link    : https://atcoder.jp/contests/abc169/tasks/abc169_b
 * Source  : AtCoder ABC 169 (was URI-beginner-sheet/H.cpp)
 * Idea    : Any zero gives 0; otherwise multiply, checking mul > 1e18 / x before each step to avoid overflow.
 * Time    : O(n)
 * Tags    : math, overflow
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    // FIX: mul=mul*n overflowed long long long before the final 1e18 check.
    // Read everything first (a single 0 makes the answer 0), then multiply while
    // checking mul > 1e18 / x before each step.
    const long long LIM = 1000000000000000000LL;
    long long mul=1,t;
    cin>>t;
    vector<long long> v(t);
    for(auto &x : v)
        cin>>x;
    for(long long x : v)
        if(x == 0)
        {
            cout<<0;
            return 0;
        }
    for(long long x : v)
    {
        if(mul > LIM / x)
        {
            cout<<"-1";
            return 0;
        }
        mul=mul*x;
    }
    cout<<mul;
}
