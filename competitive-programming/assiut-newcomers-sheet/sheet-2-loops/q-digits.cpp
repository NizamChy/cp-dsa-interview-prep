/*
 * Problem : Digits (Sheet 2 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/Q
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Print digits from last to first with % 10 and / 10 (0 is a special case).
 * Time    : O(digits) per test
 * Tags    : math, digits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int n,temp,r,t;
    cin>>t;
    while(t--)
    {
        cin>>n;

        temp=n;
        if(n==0)
            cout<<"0";
        while(temp!=0)
        {
            r=temp%10;
            cout<<r<<" ";
            temp=temp/10;
        } cout<<endl;
    }
}
