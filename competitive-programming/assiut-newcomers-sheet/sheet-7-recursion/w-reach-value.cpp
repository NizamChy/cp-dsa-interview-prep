/*
 * Problem : Reach Value (Sheet 7 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/W
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Work backwards: N is reachable if N == 1, or N divisible by 10 with N/10 reachable, or divisible by 20 with N/20 reachable.
 * Time    : O(2^log10(N)), tiny for N <= 1e12
 * Tags    : recursion, math
 */
#include <bits/stdc++.h>
using namespace std;

bool reach(long long n) {
    if (n == 1) return true;
    if (n % 10 == 0 && reach(n / 10)) return true;
    if (n % 20 == 0 && reach(n / 20)) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) {
        long long n; cin >> n;
        cout << (reach(n) ? "YES" : "NO") << '\n';
    }
}
