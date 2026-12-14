/*
 * Problem : Teams Forming (CF 1092B)
 * Link    : https://codeforces.com/problemset/problem/1092/B
 * Source  : Bootcamp contest 2 (C_2), problem G
 * Idea    : Sort and pair neighbours; add a[i+1] - a[i] for each pair.
 * Time    : O(n log n)
 * Tags    : sorting, greedy
 */
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int N;
    int a[1000];
    cin>>N;
    int ans = 0;

    for(int i = 1; i <= N; i ++)
        cin>>a[i];

    sort(a + 1, a + 1 + N);

    for(int i = 1; i <= N; i += 2)
        ans += (a[i + 1] - a[i]);

    cout<<ans;
}
