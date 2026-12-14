/*
 * Problem : GCD (Sheet 2 L), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/L
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/nn.cpp)
 * Idea    : Modulo form of Euclid's algorithm.
 * Time    : O(log min(a,b))
 * Tags    : number theory, gcd
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long a,b,rem,t1,t2;
    cin>>a >>b;
    t1=a;
    t2=b;
    while(t2!=0)
    {
        rem=t1%t2; //rem=24%54=6
        t1=t2;//t1=54,,,
        t2=rem;//6
    }
    cout<<t1<<endl;
}
