/*
 * Problem : Strong Password (HackerRank)
 * Link    : https://www.hackerrank.com/challenges/strong-password/problem
 * Source  : Bootcamp contest 2 (C_2), problem C
 * Idea    : Answer = max(missing character types, 6 - n).
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,i,lc=0,uc=0,sc=0,d=0,more=0;
    cin>>n;
    char s[n+1]; // FIX: cin >> s writes n characters plus the terminating '\0'
    cin>>s;
    for(i=0; i<n; i++)
    {
        if(s[i] >= 'A' && s[i] <= 'Z')
            uc=1;
        else if(s[i] >= 'a' && s[i] <= 'z')
            lc=1;
        else if(s[i] >= '0' && s[i] <= '9')
            d=1;
        else
            sc=1;

    }
    if(sc==0)
        more++;
    if(lc==0)
        more++;
    if(uc==0)
        more++;
    if(d==0)
        more++;
    if(n<6)
    {
        if(6-n>more)
            cout<<6-n;
        else
            cout<<more;
    }
    else
        cout<<more;
}
