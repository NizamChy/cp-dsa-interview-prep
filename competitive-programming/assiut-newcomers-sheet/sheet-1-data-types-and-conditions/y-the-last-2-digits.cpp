/*
 * Problem : The last 2 digits (Sheet 1 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/Y
 * Source  : Assiut newcomers Sheet #1 (was URI-beginner-sheet/mod.cpp)
 * Idea    : Multiply the four numbers modulo 100 and print both digits.
 * Time    : O(1)
 * Tags    : math, modular arithmetic
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long a,b,c,d,mul,ans,x,last,sel;
    cin>>a>>b>>c>>d;

    mul = ((a%100)*(b%100)*(c%100)*(d%100));

        last=mul%10;
        x=mul/10;
        sel=x%10;
        cout<<sel;
        cout<<last;


}




