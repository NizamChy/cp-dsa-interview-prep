/*
 * Problem : Interval (Sheet 1 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/S
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Range checks for [0,25], (25,50], (50,75], (75,100].
 * Time    : O(1)
 * Tags    : conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    double x;
    cin>>x;
    if(x>=0 && x<=100)
    {
        if(x>=0 && x<=25)
        {
            cout<<"Interval [0,25]";
        }
        else   if(x>25 && x<=50)
        {
            cout<<"Interval (25,50]";
        }
        else  if(x>50 && x<=75)
        {
            cout<<"Interval (50,75]";
        }
        else  if(x>75 && x<=100)
        {
            cout<<"Interval (75,100]";
        }
    } else cout<<"Out of Intervals";
}
