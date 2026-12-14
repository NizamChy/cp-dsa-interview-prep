/*
 * Problem : Multiples (Sheet 1 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/J
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Multiples iff A % B == 0 or B % A == 0.
 * Time    : O(1)
 * Tags    : conditions, math
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    long long int a,b;
    cin>>a >>b;

    if(a%b==0 || b%a==0  )
        cout<<"Multiples";
    else
        cout<<"No Multiples";
}
