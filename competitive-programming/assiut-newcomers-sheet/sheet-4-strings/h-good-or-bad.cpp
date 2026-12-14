/*
 * Problem : Good or Bad (Sheet 4 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/H
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Good iff the binary string contains "010" or "101".
 * Time    : O(n) per test
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define     all(x)     x.begin(), x.end()
#define     rall(x)    x.rbegin(), x.rend()

#define     in        insert
#define     pb       push_back
#define     ff         first
#define     ss       second
#define    mp      make_pair
#define     ub      upper_bound
#define     lb        lower_bound

#define       nl          cout << "\n"
#define     YES        cout << "YES\n"
#define     NO         cout << "NO\n"
#define     Yes         cout << "Yes\n"
#define      No         cout << "No\n"

#define max3(a,b,c) max(a,max(b,c))
#define max4(a,b,c,d) max(a,max(b,max(c,d)))
#define min3(a,b,c) min(a,min(b,c))
#define min4(a,b,c,d) min(a,min(b,min(c,d)))

#define tst int t;cin>>t;while(t--)
#define sp(y, x) fixed << setprecision(x) << y

#define power(a, b) (double)pow((double)a, (double)b)
#define gcd(a, b) __gcd(a, b)
#define PI 3.1415926535

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    int i,t;
    cin>>t;
    while(t--)
    {
        int g=0;
        cin>>s;
        for(int i=0; i+2<(int)s.size(); i++) // FIX: s[i+1] / s[i+2] read past the end of the string
        {
            if(s[i]=='0' && s[i+1]=='1' &&s[i+2] == '0')
            {
                g=1;
            }
            else if (s[i]=='1' && s[i+1]=='0' && s[i+2] == '1')
            {
                g=1;
            }
        }
        if(g==1)
            cout<<"Good"<<endl;
        else
            cout<<"Bad"<<endl;
    }

}














