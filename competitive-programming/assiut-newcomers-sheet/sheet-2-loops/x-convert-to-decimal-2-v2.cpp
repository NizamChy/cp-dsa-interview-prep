/*
 * Problem : Convert To Decimal 2 (Sheet 2 X), unfinished draft
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/X
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/S_2_X.cpp)
 * Idea    : Unfinished: only builds the binary digits of n; prints nothing yet.
 * Time    : O(log n)
 * Tags    : binary
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a[32],n,i; // FIX: a[10] overflowed for n >= 1024
    cin>>n;
    for(i=0; n>0; i++)
    {
        a[i]=n%2;
        n=n/2;
    }
    for(i=i-1; i >= 0; i--)
    {
        //cout<<a[i];
    }
}
