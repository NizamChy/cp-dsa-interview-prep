/*
 * Problem : Summation from 1 to N (Sheet 1 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/G
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Gauss formula n(n+1)/2 in long long.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int n;
    cin>>n;

    n = n*(n+1)/2;
    cout <<n;
}
