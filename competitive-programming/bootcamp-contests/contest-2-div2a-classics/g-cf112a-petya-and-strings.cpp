/*
 * Problem : Petya and Strings (CF 112A)
 * Link    : https://codeforces.com/problemset/problem/112/A
 * Source  : Bootcamp contest 2 (B_C2), problem G
 * Idea    : Lowercase both strings and compare character by character.
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string a,b;
    cin>>a>>b;
    int i;
    for(i=0; i<a.size(); i++)
    {
        a[i] = tolower(a[i]);
        b[i] = tolower(b[i]);
    }
    if(a==b)
        cout<<"0"<<endl;
    else
        for(i=0; i<a.size(); i++)
        {
            if(a[i] > b[i])
            {
                cout<<"1"<<endl;
                break;
            }
            if(a[i] < b[i])
            {
                cout<<"-1"<<endl;
                break;
            }
        }
}
