/*
 * Problem : Fibonacci (Sheet 3 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/O
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Iterative Fibonacci with two rolling variables (F1 = 0, F2 = 1).
 * Time    : O(n)
 * Tags    : dp, math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int first=0, second =1,cnt=0,fibo,n;
    cin>>n;
    while(cnt<n)
    {
        if(cnt<=1)
        {
            fibo=cnt;
        }
        else
        {
            fibo =first+second;
            first=second;
            second=fibo;
        }

        cnt++;
    }
    cout<<fibo<<" ";

}



