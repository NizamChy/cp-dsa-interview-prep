/*
 * Problem : Lucky Numbers (Sheet 2 M), third version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/m.cpp)
 * Idea    : Same digit check in long long.
 * Time    : O((b-a) * digits)
 * Tags    : loops, digits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long a,b,i,flag=0;
    cin>>a>>b;
    // FIX: the old loop divided the loop variable itself (i=i/10), so it never walked the
    // range, and `i%10 != 4 || i%10 != 7` is always true. Check each number's digits.
    for(i=a; i<=b; i++)
    {
        long long x=i;
        bool lucky=(x>0);
        while(x>0)
        {
            if(x%10 != 4 && x%10 != 7)
                lucky=false;
            x/=10;
        }
        if(lucky)
        {
            cout<<i<<" ";
            flag++;
        }
    }
    if(flag==0)
        cout<<"-1";
}
