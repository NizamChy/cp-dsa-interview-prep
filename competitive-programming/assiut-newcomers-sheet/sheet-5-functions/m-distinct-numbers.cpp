/*
 * Problem : Distinct Numbers (Sheet 5 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/M
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : Sort, then count positions where the value changes.
 * Time    : O(n log n)
 * Tags    : sorting
 */
#include<bits/stdc++.h>
using namespace std;

void distinct(int x[], int t)
{
    int count =0;
    for(int i=0; i<t; i++)
    {
        if(i+1 == t || x[i] != x[i+1]) // FIX: x[t] was out of bounds
        {
            count++;
        }
    }
    cout<<count<<endl;
}
int main()
{
    int t;
    cin>>t;
    int a[t];
    for(int i=0; i<t; i++)
    {
        cin>>a[i];
    }
    sort(a, a + t);
//    for(int i=0; i<t; i++)
//    {
//        cout<<a[i]<<" ";
//    }
    distinct(a, t);
}
