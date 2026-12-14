/*
 * Problem : Frequency Array (Sheet 3 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/V
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Count occurrences of each value 1..M in an array indexed by value.
 * Time    : O(n + m)
 * Tags    : frequency array
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int i, n,m, arr[100001],coun[100001]={0};
    cin>>n>>m;
    for(i=1; i<=n; i++)
    {
        cin>>arr[i];
        if(arr[i]<=m)
            coun[arr[i]]++;
    }
    for(i=1; i<=m; i++)
    {
        cout<<coun[i]<<endl;
    }
}







