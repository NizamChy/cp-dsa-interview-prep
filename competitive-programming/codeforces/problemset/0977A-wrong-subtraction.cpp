/*
 * Problem : Wrong Subtraction (CF 977A)
 * Link    : https://codeforces.com/problemset/problem/977/A
 * Source  : Codeforces problemset
 * Idea    : Simulate k steps: divide by 10 if the last digit is 0, else subtract 1.
 * Time    : O(k)
 * Tags    : simulation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,k;
    cin>>n>>k;
    for(int i=0; i<k; i++)
    {
        if(n%10 == 0)
        {
            n/=10;
        }
        else
        {
            n--;
            //n-=1;
            //n=n-1;
        }
    }
    cout<<n;
}
