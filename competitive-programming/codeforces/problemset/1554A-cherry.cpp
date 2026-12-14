/*
 * Problem : Cherry (CF 1554A)
 * Link    : https://codeforces.com/problemset/problem/1554/A
 * Source  : Codeforces problemset (was URI-beginner-sheet/1554A_Cherry.cpp)
 * Idea    : The best subarray is always a pair of neighbours: max of a[i]*a[i+1].
 * Time    : O(n)
 * Tags    : greedy
 */
//https://codeforces.com/contest/1554/problem/A
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin>>t;
    while(t--)
    {
        long long n;
        cin>>n;
        long long ar[n+3], ans=0;
        for(int i=0; i<n; i++)
            cin>>ar[i];
        for(int i=0; i<n-1; i++)
        {
            ans = max(ans, ar[i] * ar[i+1]);
        }
        cout<<ans<<endl;
    }
}
