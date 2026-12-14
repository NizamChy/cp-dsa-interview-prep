/*
 * Problem : New Year and Hurry (CF 750A)
 * Link    : https://codeforces.com/problemset/problem/750/A
 * Source  : Bootcamp contest 4, problem A
 * Idea    : Problem i takes 5i minutes; solve while the total fits in 240 - k.
 * Time    : O(n)
 * Tags    : brute force
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int prb, mint,sum=0,cansolve=0;
    cin>>prb>>mint;
    int rest = 240 - mint;
    for(int i=1; i<=prb; i++)
    {
        sum += 5 * i;
        if(sum > rest)
            break;
        cansolve++;
    }
    cout<<cansolve<<endl;
}
