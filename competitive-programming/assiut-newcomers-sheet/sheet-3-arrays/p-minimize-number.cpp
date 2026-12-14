/*
 * Problem : Minimize Number (Sheet 3 P; same task as AtCoder ABC081 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/P
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Answer = min over all numbers of the number of times it can be halved.
 * Time    : O(n log max)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    // FIX: the old loop only printed num/2 and a debug counter for every number.
    // The answer is the minimum, over all numbers, of how many times it can be halved.
    int n,num,ans=INT_MAX;
    cin>>n;
    for(int i=1; i<=n; i++)
    {
        cin>>num;
        int k=0;
        while(num>0 && num%2==0)
        {
            num/=2;
            k++;
        }
        ans=min(ans,k);
    }
    cout<<ans<<endl;
}
