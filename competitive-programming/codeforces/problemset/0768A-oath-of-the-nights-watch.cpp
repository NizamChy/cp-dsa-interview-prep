/*
 * Problem : Oath of the Night's Watch (CF 768A)
 * Link    : https://codeforces.com/problemset/problem/768/A
 * Source  : Codeforces problemset (was newcomer-sheet-1/E.cpp)
 * Idea    : After sorting, count elements different from both the minimum and the maximum.
 * Time    : O(n log n)
 * Tags    : sorting
 */
#include<iostream>
#include<algorithm> // FIX: needed for sort
using namespace std;

int main()
{
    static int a[100005]; int n,i; // FIX: n can be 1e5 but the array held only 1e4
    cin>>n;
    for(i=0; i<n; i++)
        cin>>a[i];

    sort(a, a+n); // FIX: a[0] / a[n-1] are only the min / max after sorting
    int ans=0;
    for(i=0; i<n; i++)
    {
        if(a[i]!=a[0] && a[i]!=a[n-1])
            ans++;
    }
    cout<<ans<<endl;
    return 0;
}
