/*
 * Problem : Unfinished draft (source not identified)
 * Link    : -
 * Source  : Unknown (was URI-beginner-sheet/I.cpp)
 * Idea    : Only reads input; the commented-out lines were an attempt at a ceil(n/2) majority check.
 * Time    : O(n)
 * Tags    : draft
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,cn=0,t; // FIX: removed the int s that clashed with the array s[] below (compile error)
    int s[1001];
    cin>>n;
    // FIX: removed `cin>>s;` here: s is an array, so it did not compile
    for(i=1; i<=n; i++)
    {
        cin>>s[i];
    }


//    cin>>t;
//    while(t--)
//    {
//            cin>>s;
//    }

//    double d=n/2;
//    int d2=n/2;
//    if(d>d2)
//    {
//        d=d+1;
//    }
//    for(i=1; i<=s[n]; i++)
//    {
//        if(s[i]>=d)
//            cn=1;
//    }
//    if(cn==0)
//        cout<<"0";
//    else
//        cout<<d;
}
