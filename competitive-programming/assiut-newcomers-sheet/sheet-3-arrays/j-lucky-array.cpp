/*
 * Problem : Lucky Array (Sheet 3 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/J
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Lucky iff the minimum occurs an odd number of times.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a[100005],i,n,mini=INT_MAX,cunt=0; // FIX: mini started at 1e5 (wrong if all values are larger); 1-indexed array needs n+1 slots
    cin>>n;

    for(i=1; i<=n; i++)
    {
        cin>>a[i];
    }

    for(i=1; i<=n; i++)
    {
        if(a[i]<mini)

            mini=a[i];

    }
    for(i=1; i<=n; i++)
    {
        if(mini==a[i])
        {
            cunt++;
        }
    }
    if((cunt%2)==0)
        cout<<"Unlucky";
    else
        cout<<"Lucky";
}
