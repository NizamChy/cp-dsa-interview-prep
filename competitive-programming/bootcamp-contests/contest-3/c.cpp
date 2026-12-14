/*
 * Problem : Bootcamp contest 3, problem C (original problem not identified)
 * Link    : -
 * Source  : Bootcamp contest 3, problem C
 * Idea    : Prints yes iff lcm(a, b) <= c.
 * Time    : O(log)
 * Tags    : number theory, gcd
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,c;
    cin>>a>>b>>c;
    long long lcm = (long long)a/__gcd(a, b)*b; // FIX: a*b overflowed int
    if(lcm <= c)
        cout<<"yes";
    else
        cout<<"no";

}


//{
//    int p, q,s;
//    cin>>p>>q>>s;
//    if(p>=1 && q>=1 && p<=s && q<=s)
//    {
//        if(s%p==0 && s%q==0)
//            cout<<"yes"<<endl;
//        else
//            cout<<"no"<<endl;
//    }
//    else
//        cout<<"no"<<endl;
//
//}
