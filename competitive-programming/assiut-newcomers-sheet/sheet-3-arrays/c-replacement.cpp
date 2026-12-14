/*
 * Problem : Replacement (Sheet 3 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/C
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Positive -> 1, negative -> 2, zero stays 0.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int n,arr[100001],i;
    cin>>n;

    for(i=1; i<=n; i++)
    {
        cin>>arr[i];
    }

    for(i=1; i<=n; i++)
    {
        if(arr[i]==0)
        {
            cout<<"0 ";
        }
        else if(arr[i]>0)
        {
            cout<<"1 ";
        }
        else if(arr[i]<0)
        {
            cout<<"2 ";
        }
    }


}
