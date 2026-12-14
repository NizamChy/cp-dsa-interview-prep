/*
 * Problem : Homework (AtCoder ABC163 B)
 * Link    : https://atcoder.jp/contests/abc163/tasks/abc163_b
 * Source  : Bootcamp beginner contest 1, problem B
 * Idea    : Free days = N - sum(A_i), or -1 if negative.
 * Time    : O(m)
 * Tags    : math
 */
///bootcamp contest 1 beginner
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,t,sum=0,p,ans;
    cin>>a>>t;
    while(t--)
    {
        cin>>p;
        sum=sum+p;
    }
    ans=a-sum;
    if(ans<0)
        cout<<"-1";
    else
        cout<<ans;
}

