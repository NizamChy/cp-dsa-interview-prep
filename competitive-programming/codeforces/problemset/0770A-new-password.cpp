/*
 * Problem : New Password (CF 770A)
 * Link    : https://codeforces.com/problemset/problem/770/A
 * Source  : Codeforces problemset
 * Idea    : Cycle through the first k letters: 'a' + i % k.
 * Time    : O(n)
 * Tags    : strings, constructive
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,k;
    cin>>n>>k;
    string s;//="";
    for(int i=0; i<n; i++)
    {
        s+=(char)((int)'a'+(i%k));
    }
    cout<<s<<endl;
}
