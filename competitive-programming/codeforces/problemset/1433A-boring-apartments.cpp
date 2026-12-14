/*
 * Problem : Boring Apartments (CF 1433A)
 * Link    : https://codeforces.com/problemset/problem/1433/A
 * Source  : Codeforces problemset
 * Idea    : Keystrokes = 10*(digit-1) plus 1+2+..+len for the last number's length.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        int N=n;
        int digit = n%10;
        int cnt=0;
        while(n>0)
        {
            n/=10;
            cnt++;
        }
        if(cnt==1)
        {
            cout<<((digit*10)-10)+1<<endl;
        }
        else if(cnt==2)
        {
            cout<<((digit*10)-10)+3<<endl;
        }
        else if(cnt==3)
        {
            cout<<((digit*10)-10)+6<<endl;
        }
        else if(cnt==4)
        {
            cout<<((digit*10)-10)+10<<endl;
        }
    }


}
