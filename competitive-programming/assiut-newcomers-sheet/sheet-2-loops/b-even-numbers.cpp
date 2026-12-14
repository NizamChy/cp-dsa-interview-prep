/*
 * Problem : Even Numbers (Sheet 2 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/B
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Print the even numbers up to N, or -1 if there are none.
 * Time    : O(n)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i;
    cin>>n;
    {
        if(n==1)
            cout<<"-1";
        for(i=2; i<=n; i++)
        {
            if(i%2==0)
                cout<<i<<endl;

        }
    }
}
