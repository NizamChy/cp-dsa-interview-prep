/*
 * Problem : Max and Min (Sheet 1 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/K
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Pick min and max of three values with comparisons.
 * Time    : O(1)
 * Tags    : conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int a,b,c;
    cin>>a >>b >>c;

    if(a<=b &&  a<=c)

        cout<<a;
        else if(b<=a && b<=c)
            cout<<b;
        else
            cout<<c;

    cout<<" ";
    if(a>=b && a>=c)

        cout<<a;
        else if(b>=a && b>=c)
            cout<<b;
        else
            cout<<c;


}
