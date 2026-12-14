/*
 * Problem : Sequence of Numbers and Sum (Sheet 2 R), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/R
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/R.cpp)
 * Idea    : Swap so a <= b, then print and sum a..b.
 * Time    : O(range) per pair
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,temp,i;

    while(true)
    {
        int ans=0;
        cin>>a>>b;
        if(a<=0 || b<=0)
            break;
        else
        {
            if(a>b)
            {
                temp=a;
                a=b;
                b=temp;
            }
            for( i=a; i<=b; i++)
            {
                cout<<i<<" ";
                ans+=i;
            }
            cout<<"sum ="<<ans<<endl;
        }
    }

}





