/*
 * Problem : Digits Summation (Sheet 1 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/F
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Add the last digits (x % 10) of both numbers.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int n,m, sum;
    cin>>n>>m;

    n=n%10;
    m=m%10;

    sum=n+m;
    cout<<sum;
}
