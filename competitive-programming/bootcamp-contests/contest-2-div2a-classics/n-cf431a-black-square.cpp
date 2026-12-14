/*
 * Problem : Black Square (CF 431A)
 * Link    : https://codeforces.com/problemset/problem/431/A
 * Source  : Bootcamp contest 2 (B_C2), problem N
 * Idea    : Add the calorie cost of each strip touched.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,c,d,ans=0,i;
    cin>>a>>b>>c>>d;

    string s;
    cin>>s;
    for(i=0; i<s.size(); i++)
    {
        if(s[i]=='1')
            ans+=a;
        else if(s[i]=='2')
            ans+=b;
        else if(s[i]=='3')
            ans+=c;
        else if(s[i]=='4')
            ans+=d;
    }
    cout<<ans<<endl;
}
