/*
 * Problem : Max (Sheet 2 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/E
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Linear scan for the maximum.
 * Time    : O(n)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,mex;
    static int arr[100005]; // FIX: 1-indexed reads go up to arr[n], past the old arr[1000]
    cin>>n;

    for(i=1; i<=n; i++)
        cin>>arr[i];
        mex=arr[1];

    for(i=1; i<=n; i++)
    {
        if(mex<arr[i])
            mex=arr[i];
    }
    cout<<mex;
}
