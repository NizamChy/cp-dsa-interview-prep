/*
 * Problem : Insomnia cure (CF 148A)
 * Link    : https://codeforces.com/problemset/problem/148/A
 * Source  : Bootcamp contest 4, problem B
 * Idea    : Count i in [1, d] divisible by any of k, l, m, n.
 * Time    : O(d)
 * Tags    : brute force, math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int k,l,m,n,t,flag=0;
    cin>>k>>l>>m>>n>>t;
    for(int i=1; i<=t; i++)
    {
        if(i%k == 0 || i%l==0 || i%m==0 ||i%n==0)
        {
            flag++;
        }
    }
    cout<<flag<<endl;
}
