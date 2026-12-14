/*
 * Problem : Multiplication table (Sheet 2 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/F
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Print n * i = n*i for i = 1..12.
 * Time    : O(1)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i;
    cin>>n;
    for(i=1; i<=12; i++) //1 * 1 = 1
    {
        cout<<n <<" * " <<i <<" = " <<n*i <<endl;
    }
}
