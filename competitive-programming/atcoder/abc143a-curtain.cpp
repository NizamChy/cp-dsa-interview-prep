/*
 * Problem : Curtain (ABC143 A)
 * Link    : https://atcoder.jp/contests/abc143/tasks/abc143_a
 * Source  : AtCoder ABC 143 (was newcomer-sheet-1/B.cpp)
 * Idea    : Uncovered width = max(0, A - 2B).
 * Time    : O(1)
 * Tags    : math
 */
#include<iostream>
using namespace std;
int main()
{

    int a,b,ans;
    cin>>a >>b;
    ans=a-(b*2);
    if(ans>0)
    {
       cout<<ans;
    }
   else
        cout<<"0";
}
