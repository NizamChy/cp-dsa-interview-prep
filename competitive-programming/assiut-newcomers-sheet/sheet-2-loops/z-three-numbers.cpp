/*
 * Problem : Three Numbers (Sheet 2 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/Z
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Fix x and y, then z = S - x - y is forced; count when 0 <= z <= K.
 * Time    : O(K^2)
 * Tags    : brute force, math
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int s,k,x,y,z,count=0;
    cin>>k >>s;
    for(x=0; x<=k; x++)
    {
        for(y=0; y<=k; y++)
        {
            z= s-(x+y);
            if(z>=0 && z<=k)
                count++;
        }
    }
    cout <<count;


}
