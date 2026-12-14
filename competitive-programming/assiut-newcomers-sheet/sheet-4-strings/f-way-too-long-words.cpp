/*
 * Problem : Way Too Long Words (Sheet 4 F; same task as CF 71A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/F
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Abbreviate words longer than 10 characters.
 * Time    : O(total length)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin>>t;
    string s;

    while(t--)
    {
        cin>>s;
        int l = s.size(),i,count=0;
        if(l<=10)
            cout<<s<<endl;
        else
        {
            for(i=0; i<l; i++)
            {
                count++;
            }
            cout<<s[0]<<count-2<<s[l-1]<<endl;
        }
    }
}
