/*
 * Problem : Lowest Number (Sheet 3 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/E
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Track the minimum and its first (1-based) position.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a[100005],i,n,mini=INT_MAX,pos=0; // FIX: mini and pos were uninitialized; 1-indexed array needs n+1 slots
    cin>>n;

    for(i=1; i<=n; i++)
    {
        cin>>a[i];
    }
    for(i=1; i<=n; i++)
    {
        if(a[i]<mini)
        {
            mini = a[i];
            pos = i;
        }
    }
    cout<<mini <<" "<<pos;
}
