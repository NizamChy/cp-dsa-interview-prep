/*
 * Problem : Age in Days (Sheet 1 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/R
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Years = d/365, months = (d%365)/30, days = (d%365)%30.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,x,months,days,years;
    cin>>a;

   years=a/365;
   x=a%365;
   months= x/30;
   days=x%30;

    cout<<years<<" years"<<endl;

    cout<<months<<" months"<<endl;

    cout<<days<<" days"<<endl;

}
