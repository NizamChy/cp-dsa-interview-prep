/*
 * Problem : Bear and Big Brother (CF 791A)
 * Link    : https://codeforces.com/problemset/problem/791/A
 * Source  : Codeforces problemset
 * Idea    : Simulate years: a *= 3, b *= 2 until a > b.
 * Time    : O(log)
 * Tags    : simulation
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    int a,b,i;
    cin>>a>>b;
    for(i=1 ; ; i++)
    {
        a=a*3;
        b=b*2;
        if(a>b)
            break;
    }
    cout<<i<<endl;
}
