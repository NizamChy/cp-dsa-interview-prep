/*
 * Problem : Way Too Long Words (CF 71A)
 * Link    : https://codeforces.com/problemset/problem/71/A
 * Source  : Codeforces problemset
 * Idea    : Words longer than 10 become first letter + (length-2) + last letter.
 * Time    : O(total length)
 * Tags    : strings
 */
//https://codeforces.com/problemset/problem/71/A
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    while(n--)
    {
        string s;
        cin>>s;
        if(s.size() > 10)
        {
            int last = s.size();
            int len = s.size() - 2;
            cout<<s[0]<<len<<s[last-1]<<endl;
        }
        else
            cout<<s<<endl;
    }
}
