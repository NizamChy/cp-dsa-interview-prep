/*
 * Problem : Lucky Numbers (Sheet 2 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/M
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Print every number in [a, b] made only of digits 4 and 7, or -1.
 * Time    : O((b-a) * digits)
 * Tags    : loops, digits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    // FIX: the old version hard-coded answers for a few ranges (e.g. a=5, b=10 printed
    // nothing). Check the digits of every number in [a, b] instead.
    int a,b,i;
    cin>>a >>b;
    bool found=false;
    for(i=a; i<=b; i++)
    {
        int x=i;
        bool lucky=(x>0);
        while(x>0)
        {
            if(x%10!=4 && x%10!=7)
                lucky=false;
            x/=10;
        }
        if(lucky)
        {
            cout<<i<<" ";
            found=true;
        }
    }
    if(!found)
        cout<<"-1";
}
