/*
 * Problem : Interesting drink (CF 706B)
 * Link    : https://codeforces.com/problemset/problem/706/B
 * Source  : Codeforces problemset
 * Idea    : Sort prices; per query count prices <= m with an upper-bound binary search.
 * Time    : O((n+q) log n)
 * Tags    : binary search, sorting
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    int a[n];
    for(int i=0; i<n; i++)
    {
        cin>>a[i];
    }
    sort(a, a+n);
    int q;
    cin>>q;
    while(q--)
    {
        int k;
        cin>>k;
        // FIX: the old search used q (the query counter) and n (the array size) as its
        // bounds, so it destroyed both after the first query. Use separate bounds.
        int lo=0, hi=n;
        while(lo<hi)
        {
            int mid =(lo+hi)/2;
            if(a[mid] <= k)
            {
                lo=mid+1;
            }
            else
                hi=mid;
        }
        cout<<lo<<'\n';
    }
}

/*
int main()
{
    int t;
    cin>>t;
    int shops[t];
    for(int i=1; i<=t; i++)
    {
        cin>>shops[i];
    }
    sort(shops, shops+t);

//    for(int i=0; i<t; i++)
//    {
//        cout<<shops[i]<<" ";
//    }
    int days; //count=0;
    cin>>days;
    int coins[days];
//    for(int i=0; i<days; i++)
//    {
//        cin>>coins[i];
//    }
    for(int i=1; i<=days; i++)
    {

        cin>>coins[i];

        for(int i=1; i<=t; i++)
        {

            if(coins[i] >= shops[i])
            {
                count++;
            }
        }
        cout<<count<<endl;

    }

}
*/




