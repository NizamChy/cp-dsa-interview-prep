/*
 * Problem : Positions in array (Sheet 3 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/D
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Print A[i] = v for every value <= 10.
 * Time    : O(n)
 * Tags    : arrays
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n, A[100000],i;

    cin>>n;
    for(i=0; i<n; i++)
    {
        cin>>A[i];
    }
    for(i=0; i<n; i++)
    {
        if(A[i]<=10)
        {
             cout<<"A[" <<i <<"] = " <<A[i] <<endl;
        }

    }

}
