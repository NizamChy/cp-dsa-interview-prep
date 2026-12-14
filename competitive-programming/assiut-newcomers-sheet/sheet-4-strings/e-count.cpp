/*
 * Problem : Count (Sheet 4 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/E
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Add s[i] - '0' over the digit string.
 * Time    : O(n)
 * Tags    : strings, digits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin>>s;
    int sum=0,i,a;
    for(i=0; i<s.size(); i++)
    {
        //a=s[i];
        //sum+=s[i]-0;
        sum+=s[i]-48;
    }
    cout<<sum;

}
