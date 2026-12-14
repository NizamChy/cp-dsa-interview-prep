/*
 * Problem : Magnets (CF 344A)
 * Link    : https://codeforces.com/problemset/problem/344/A
 * Source  : Bootcamp contest 2 (B_C2), problem J
 * Idea    : Groups = number of positions where a magnet differs from the next one.
 * Time    : O(n)
 * Tags    : implementation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,i;
    cin>>a;
    int coun=0, arr[100000];
    for(i=0; i<a; i++)
    {
        cin>>arr[i];
    }
    for(i=0; i<a; i++)
    {
        if(i+1 == a || arr[i] != arr[i+1]) // FIX: arr[a] was read uninitialized
            coun++;
    }
    cout<<coun<<endl;

}
