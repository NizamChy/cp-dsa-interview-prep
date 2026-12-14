/*
 * Problem : Bear and Big Brother (CF 791A)
 * Link    : https://codeforces.com/problemset/problem/791/A
 * Source  : Bootcamp contest 2 (B_C2), problem C
 * Idea    : Simulate a *= 3, b *= 2 until a > b.
 * Time    : O(log)
 * Tags    : simulation
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int limak,bob,i;
    cin>>limak>>bob;
    for(i=1; ; i++)
    {
        limak = limak*3;
        bob = bob*2;
        if(limak>bob)
            break;
    }
    cout<<i<<endl;
}
