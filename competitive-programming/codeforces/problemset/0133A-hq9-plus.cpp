/*
 * Problem : HQ9+ (CF 133A)
 * Link    : https://codeforces.com/problemset/problem/133/A
 * Source  : Codeforces problemset
 * Idea    : Output appears iff the program contains H, Q or 9.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    string s;
    cin>>s;
    for(int i=0; i<s.size(); i++)
    {
        if(s[i]=='H' || s[i]=='Q' || s[i]=='9' )
        {
            cout<<"YES"<<endl;
            return 0;
        }
    }
    cout<<"NO"<<endl;
    return 0;
}
