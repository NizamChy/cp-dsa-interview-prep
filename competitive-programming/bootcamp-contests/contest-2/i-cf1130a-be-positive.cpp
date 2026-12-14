/*
 * Problem : Be Positive (CF 1130A)
 * Link    : https://codeforces.com/problemset/problem/1130/A
 * Source  : Bootcamp contest 2 (C_2), problem I
 * Idea    : d = 1 if positives >= ceil(n/2), d = -1 if negatives >= ceil(n/2), else 0.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    double fi;
    if(n%2==0)
        fi = n/2;
    else
        fi = n/2+1;

    int cnt = 0,uncnt = 0; // FIX: cnt started at 1
    for(int i = 0; i<n; i++)
    {
        int a;
        cin >> a;
        if(a>0)
            cnt++;
        else if(a<0)
            uncnt++;
    }
    // FIX: print a valid divisor d (1 or -1) instead of the count, and handle negatives.
    if(cnt>=fi)
        cout<<1<<endl;
    else if(uncnt>=fi)
        cout<<-1<<endl;
    else
        cout<<0<<endl;






//    if(cnt>=fi)
//        cout<<2<<endl;
//    else if(uncnt>=fi)
//        cout<<-2<<endl;
//    else
//        cout<<0<<endl;
}


