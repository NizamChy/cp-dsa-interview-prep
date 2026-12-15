/*
 * Problem : Construct The Sum (Sheet 10 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/E
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Impossible iff s > 1 + 2 + ... + n. Otherwise go from n down to 1 and take i whenever
 *           it fits in the remaining sum; once the remainder drops below i it is taken exactly later.
 * Time    : O(n) per test
 * Tags    : greedy, math, constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long n, s;
        cin >> n >> s;
        if (s > n * (n + 1) / 2) { cout << -1 << '\n'; continue; }
        vector<long long> picked;
        for (long long i = n; i >= 1 && s > 0; i--)
            if (i <= s) { picked.push_back(i); s -= i; }
        reverse(picked.begin(), picked.end());
        cout << picked.size();
        for (long long v : picked) cout << ' ' << v;
        cout << '\n';
    }
    return 0;
}
