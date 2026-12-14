/*
 * Problem : Two numbers (Sheet 1 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/H
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : floor / ceil / round of A/B using floating division.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    long double a,b,f,c,r,ans;
    cin>>a>>b;

    ans = (double)a/b;

    f=floor(ans);
    c=ceil(ans);
    r=round(ans);

    //floor 10 / 4 = 2
    // FIX: print as integers; long double printed 1e+06-style output for big values
    cout<<"floor " <<(long long)a <<" / " <<(long long)b <<" = " <<(long long)f <<endl;
    cout<<"ceil " <<(long long)a <<" / " <<(long long)b <<" = " <<(long long)c<<endl;
    cout<<"round " <<(long long)a <<" / " <<(long long)b <<" = " <<(long long)r<<endl;

}
