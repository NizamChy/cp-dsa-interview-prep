/*
 * Problem : Watermelon (CF 4A)
 * Link    : https://codeforces.com/problemset/problem/4/A
 * Source  : Codeforces problemset
 * Idea    : Split into two positive even parts iff w is even and w > 2.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    if(n%2 == 0 && n>2)
        cout<<"YES"<<endl;
    else
        cout<<"NO"<<endl;
}
