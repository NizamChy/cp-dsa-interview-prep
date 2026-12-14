/*
 * Problem : Even, Odd, Positive and Negative (Sheet 2 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/C
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : One pass with four counters.
 * Time    : O(n)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int i,n,num,e=0,o=0,p=0,m=0;
    cin>>n;
    for(i=1; i<=n; i++)
    {
        cin>>num;
        if(num%2==0)
            e++;
        if(num%2!=0)
            o++;
        if(num>0)
            p++;
        if(num<0)
            m++;
    }
    cout<<"Even: "<<e<<endl;
    cout<<"Odd: "<<o<<endl;
    cout<<"Positive: "<<p<<endl;
    cout<<"Negative: "<<m<<endl;

}
