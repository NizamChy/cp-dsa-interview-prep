/*
 * Problem : Bounding (AtCoder ABC130 B)
 * Link    : https://atcoder.jp/contests/abc130/tasks/abc130_b
 * Source  : Bootcamp contest 2 (C_2), problem F
 * Idea    : Running sum of jumps starting at 0; count positions <= X.
 * Time    : O(n)
 * Tags    : prefix sums
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int N,x,i,a[10001]={0},ans=0 /* FIX: the loop starts at i=0, so a[0] must be 0 (first bounce at 0) */,flag=0;
    cin>>N;
    cin>>x;
    for(i=1; i<=N; i++)
        cin>>a[i];

    for(i=0; i<=N; i++)
    {
        ans+=a[i];
        if(ans<=x)
        {
            flag++;
        }
    }

    cout<<flag;


}
