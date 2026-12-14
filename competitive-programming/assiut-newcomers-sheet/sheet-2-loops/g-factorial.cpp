/*
 * Problem : Factorial (Sheet 2 G)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/G
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Iterative factorial per test case in long long (fits up to 20!).
 * Time    : O(n) per test
 * Tags    : loops, math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int n,t,fact=1,i;
    cin>>t;
    while(t--)
    {
        cin>>n;
        for(i=1; i<=n; i++)
            fact=fact*i;
            cout<<fact<<endl;
            fact=1;
    }


}
