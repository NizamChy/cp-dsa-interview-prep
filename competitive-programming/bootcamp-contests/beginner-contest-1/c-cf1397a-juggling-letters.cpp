/*
 * Problem : Juggling Letters (CF 1397A)
 * Link    : https://codeforces.com/problemset/problem/1397/A
 * Source  : Bootcamp beginner contest 1, problem C
 * Idea    : Possible iff every letter's total count is divisible by n.
 * Time    : O(total length) per test
 * Tags    : strings, counting
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int T, num[300];
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        memset(num, 0, sizeof(num)); // FIX: counts were never initialized nor reset between test cases

        for(int i = 1; i <= n; i++)
        {
            string s;
            cin>>s;
            for(int i = 0; i < s.size(); i++)
                num[s[i]-'A']++;
        }
        int ok = 1;
        for(int i = 0; i <= 100; i++)
        {
            if(num[i]%n!=0)
            {
                ok = 0;
                break;
            }
        }
        if(ok)
            cout<<"YES"<<endl;
        else
         cout<<"NO"<<endl;
    }

}
