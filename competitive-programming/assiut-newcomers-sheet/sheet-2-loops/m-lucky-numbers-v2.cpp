/*
 * Problem : Lucky Numbers (Sheet 2 M), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/lucky2.cpp)
 * Idea    : Flag any digit that is not 4/7; print numbers with no flag.
 * Time    : O((b-a) * digits)
 * Tags    : loops, digits
 */
#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a,b,c=0;
    cin>>a>>b;
    for(int i=a; i<=b; i++)
    {
        int n=i;
        int flag =0;
        while(n != 0)
        {
            int ans=n%10;
            n /= 10;
            if(ans != 4 && ans != 7) // FIX: `ans==4 && ans==7` is never true; flag any digit that is not 4 or 7
                flag = 1;

        }
        if(flag == 0) // FIX: print numbers that have no unlucky digit
        {
            c=1;
            cout<<i<<" ";
        }
    }
    if(c==0)
        cout<<"-1";

}

