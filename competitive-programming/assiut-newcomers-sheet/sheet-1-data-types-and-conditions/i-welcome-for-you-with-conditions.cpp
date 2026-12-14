/*
 * Problem : Welcome for you with Conditions (Sheet 1 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/I
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Yes iff A >= B.
 * Time    : O(1)
 * Tags    : conditions
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    double a,b;
    cin>>a >>b;

    if(a>=b)
        cout<<"Yes";
    else
        cout<<"No";
}
