/*
 * Problem : Air Conditioner (ABC174 A)
 * Link    : https://atcoder.jp/contests/abc174/tasks/abc174_a
 * Source  : AtCoder ABC 174 (was newcomer-sheet-1/A.cpp)
 * Idea    : Yes iff X >= 30.
 * Time    : O(1)
 * Tags    : beginner
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int x;
    cin>>x;

    if(x>=30)
        cout<<"Yes";
    else
        cout<<"No";
}
