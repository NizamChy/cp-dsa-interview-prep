/*
 * Problem : Sorting (Sheet 3 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/H
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Exchange sort (std::sort would be O(n log n)).
 * Time    : O(n^2)
 * Tags    : sorting
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n, a[100005],i,mini,temp,j; // FIX: 1-indexed array needs n+1 slots
    cin>>n;
    for(i=1; i<=n; i++)
    {
        cin>> a[i];
    }
    for(i=1; i<=n; i++)
    {
        for(j=i; j<=n; j++)
        {
            if(a[i]>a[j])
            {
                temp=a[j];
                a[j]=a[i];
                a[i]=temp;
            }
        }
    }
    for(i=1; i<=n; i++)
    {
        cout<<a[i]<<" ";
    }
}
