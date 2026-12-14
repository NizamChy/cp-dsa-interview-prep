/*
 * Problem : Sequence of Numbers and Sum (Sheet 2 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/R
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Until a non-positive pair, print the range between the two numbers and its sum.
 * Time    : O(range) per pair
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int a,b,sum,i;

    while(1)
    {
        sum=0;
        cin>>a >>b;
        if(a==b)
            cout<<a <<" sum ="<<a<<endl;
        else if(a<=0 || b<=0)
            break;

        else if(a<b)
        {
            for(i=a; i<=b; i++)
            {
                cout<<i<<" ";
                sum=sum+i;
            }
            cout<<" " <<"sum =" <<sum<<endl;
        }
        else if(a>b)

        {
            for(i=b; i<=a; i++)
            {
                cout<<i<<" ";

                sum=sum+i;
            }
            cout<<" " <<"sum =" <<sum<<endl;
        }
    }

}
