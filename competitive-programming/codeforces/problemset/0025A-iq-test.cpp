/*
 * Problem : IQ test (CF 25A)
 * Link    : https://codeforces.com/problemset/problem/25/A
 * Source  : Codeforces problemset
 * Idea    : Count evens and odds, remembering the last index of each; the minority parity is the odd one out.
 * Time    : O(n)
 * Tags    : brute force
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    int i,t,even=0,odd=0,x,y;
    cin>>t;
    int a[t];
    for(int i=0; i<t; i++)
    {
        cin>>a[i];
    }
    for(i=0; i<t; i++)
    {
        if(a[i] % 2 == 0)
        {
            even++;
            x=i;
        }
        else
        {
            odd++;
            y=i;
        }
    }
    if(even<odd)
        cout<<x+1;
    else
        cout<<y+1;

}
