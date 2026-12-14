/*
 * Problem : AccurateLee (CF 1369B)
 * Link    : https://codeforces.com/problemset/problem/1369/B
 * Source  : Codeforces problemset
 * Idea    : If the string is not sorted, keep the leading 0s, one 0 for the messy middle, and the trailing 1s.
 * Time    : O(n)
 * Tags    : greedy, strings
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        string s;
        cin>>s;
        int x=0, y=n-1;
        while(x<n && s[x] == '0') // FIX: check the bound before reading s[x]
            x++;
        while(y>=0 && s[y] == '1') // FIX: check the bound first (s[-1] was out of bounds)
            y--;
        if(y<x)
        {
            cout<<s<<endl;
        }
        else
        {
            string ans=""; // FIX: was " ", which printed a stray leading space
            for(int i=0; i<x; i++) ans+='0';
                ans +='0';

            for(int i=y; i<n-1; i++) ans+='1';

            cout<<ans<<endl;
        }
    }



}
