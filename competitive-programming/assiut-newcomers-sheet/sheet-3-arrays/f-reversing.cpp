/*
 * Problem : Reversing (Sheet 3 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/F
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Print the array from the back.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n, a[100005],i; // FIX: 1-indexed array needs n+1 slots
    cin>>n;
    for(i=1; i<=n; i++)
    {
        cin>>a[i];
    }
    for(i=n; i>=1; i--)
    {
        cout<<a[i] <<" ";
    }

}
