/*
 * Problem : The Brothers (Sheet 1 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/L
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Brothers iff the two second names are equal.
 * Time    : O(1)
 * Tags    : strings, conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string str1,str2,str3,str4;
    cin >>str1 >>str2 >>str3 >>str4;

    if(str2==str4)
        cout<<"ARE Brothers";
    else
        cout<<"NOT";

}
