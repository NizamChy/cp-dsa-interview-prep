/*
 * Problem : Difference (Sheet 1 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/D
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Difference = A*B - C*D in long long.
 * Time    : O(1)
 * Tags    : math, overflow
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    long long int a,b,c,d,x;
    cin>>a >>b >>c >>d;

    x=(a*b)-(c*d);

    cout<<"Difference = " <<x;

}
