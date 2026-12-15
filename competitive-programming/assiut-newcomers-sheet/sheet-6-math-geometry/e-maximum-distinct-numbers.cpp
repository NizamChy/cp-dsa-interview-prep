/*
 * Problem : Maximum Distinct Numbers (Sheet 6 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/E
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Greedy uses 1, 2, ..., k; answer is the largest k with k(k+1)/2 <= N, found by binary search.
 * Time    : O(log n)
 * Tags    : math, binary search, greedy
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll n;
    cin >> n;
    ll lo = 0, hi = 2000000000LL;  // hi*(hi+1)/2 > 10^18
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if ((__int128)mid * (mid + 1) / 2 <= n) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
}
