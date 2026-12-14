/*
 * Problem : Palindrome Array (Sheet 3 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/G
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Build the reversed copy and compare element by element.
 * Time    : O(n)
 * Tags    : arrays, palindrome
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int n, a[100005],b[100005],i,j,flag=0;

    cin>>n; // FIX (above): arrays are 1-indexed, so they need n+1 slots
    for(i=1; i<=n; i++)
    {
        cin>>a[i];
    }
    for(i=1, j=n; j>=1; i++,j--)
    {
        b[i] = a[j];
    }
    for(i=1; i<=n; i++)
    {
        if(a[i]!=b[i])
          {
              flag = 1;
              break;
          }
    }
    if(flag==0)
        cout<<"YES";
    else
        cout<<"NO";
}
