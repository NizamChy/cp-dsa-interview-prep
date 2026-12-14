/*
 * Problem : Nearly Lucky Number (CF 110A)
 * Link    : https://codeforces.com/problemset/problem/110/A
 * Source  : Codeforces problemset
 * Idea    : Count digits 4/7; the count itself must be 4 or 7 (it is at most 18).
 * Time    : O(digits)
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
    int cnt=0;

    for(int i=0; i<s.size(); i++)
    {
        if(s[i] == '4' || s[i] == '7' )
        {
            cnt++;
        }
    }
    if(cnt == 4 || cnt ==7)
        cout<<"YES"<<endl;
    else
        cout<<"NO"<<endl;


}
