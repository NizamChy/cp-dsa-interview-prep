/*
 * Problem : Stones on the Table (CF 266A)
 * Link    : https://codeforces.com/problemset/problem/266/A
 * Source  : Bootcamp contest 2 (B_C2), problem L
 * Idea    : Count adjacent equal pairs.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,same=0;
    cin>>n;
    string s;
    cin>>s;
    for(int i=0; i<n; i++)
    {
        if(s[i] == s[i+1])
        {
            same++;
        }
    }
    cout<<same<<endl;
}
