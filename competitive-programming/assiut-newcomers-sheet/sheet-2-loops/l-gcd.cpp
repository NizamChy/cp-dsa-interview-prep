/*
 * Problem : GCD (Sheet 2 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/L
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Subtraction form of Euclid's algorithm.
 * Time    : O(max(a,b)) worst
 * Tags    : number theory, gcd
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n1,n2;
    cin>>n1 >>n2;
    while(n1!=n2)
    {
        if(n1>n2)
            n1=n1-n2;
        else
            n2=n2-n1;
    }
    cout<<n1;

}
