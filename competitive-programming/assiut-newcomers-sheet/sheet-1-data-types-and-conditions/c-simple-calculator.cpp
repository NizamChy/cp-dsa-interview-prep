/*
 * Problem : Simple Calculator (Sheet 1 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/C
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Print sum, product and difference in long long.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    long long int X,Y,sum,mul,sub;
    cin >>X >>Y;

    sum = X+Y;
    mul = X*Y;
    sub = X-Y;

    cout<<X <<" + " <<Y <<" = " <<sum <<endl;
    cout<<X <<" * " <<Y <<" = " <<mul <<endl;
    cout<<X <<" - " <<Y <<" = " <<sub;

}
