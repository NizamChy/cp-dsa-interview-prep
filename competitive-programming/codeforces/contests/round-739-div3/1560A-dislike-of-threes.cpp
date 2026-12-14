/*
 * Problem : Dislike of Threes (CF 1560A)
 * Link    : https://codeforces.com/problemset/problem/1560/A
 * Source  : Codeforces Round 739 (Div. 3), problem A
 * Idea    : Walk the integers, skipping those divisible by 3 or ending in 3, until the k-th one.
 * Time    : O(k) per test
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    // FIX: the original contest attempt (n%3 checks and hard-coded "10"/"11") did not
    // solve the task. Simulate instead: walk 1, 2, 3, ... skipping numbers divisible
    // by 3 or ending in 3, and stop at the k-th kept number.
    int t;
    cin>>t;
    while(t--)
    {
        int k, x=0, cnt=0;
        cin>>k;
        while(cnt<k)
        {
            x++;
            if(x%3 != 0 && x%10 != 3)
                cnt++;
        }
        cout<<x<<endl;
    }
}
