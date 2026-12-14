/*
 * Problem : Sum of Consecutive Odd Numbers (Sheet 2 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/S
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Sum the odd numbers strictly between x and y.
 * Time    : O(range) per test
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,i,sum,t;
    cin>>t;
    while(t--)
    {
        sum=0;
        cin>>a >>b;
        if(a<b)
        {
            for(i=a+1; i<b; i++)
            {
                if(i%2!=0)
                {
                    //cout<<i<<" ";
                    sum=sum+i;
                }
            }
            cout<<sum<<endl;
        }
        else  if(a>b)
        {
            for(i=b+1; i<a; i++)
            {
                if(i%2!=0)
                {
                    //cout<<i<<" ";
                    sum=sum+i;
                }
            }
            cout<<sum<<endl;
        }
        else
            cout<<"0"<<endl;
    }

}
