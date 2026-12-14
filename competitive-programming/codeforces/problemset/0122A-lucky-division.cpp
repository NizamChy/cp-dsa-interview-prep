/*
 * Problem : Lucky Division (CF 122A)
 * Link    : https://codeforces.com/problemset/problem/122/A
 * Source  : Codeforces problemset
 * Idea    : n <= 1000, so test divisibility by every lucky number up to 1000.
 * Time    : O(1)
 * Tags    : number theory, brute force
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main ()
{
    int n;
    cin>>n;
    if(n%4==0 ||n%7==0 || n%44==0 || n%47==0 || n%77==0 || n%74==0 || n%444==0 || n%447==0 ||n%474==0||n%744==0 || n%747==0 || n%477 == 0 ||n%777==0)
        cout<<"YES"<<endl;
    else
        cout<<"NO"<<endl;



}
