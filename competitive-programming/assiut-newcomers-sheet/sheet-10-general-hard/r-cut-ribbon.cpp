/*
 * Problem : Cut Ribbon (Sheet 10 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/R
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : dp[len] = max pieces that exactly cover length len (-inf if impossible);
 *           dp[len] = 1 + max(dp[len-a], dp[len-b], dp[len-c]).
 * Time    : O(n)
 * Tags    : dp
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b, c;
    cin >> n >> a >> b >> c;
    const int NEG = INT_MIN / 2;
    vector<int> dp(n + 1, NEG);
    dp[0] = 0;
    for (int len = 1; len <= n; len++)
        for (int p : {a, b, c})
            if (len >= p && dp[len - p] != NEG) dp[len] = max(dp[len], dp[len - p] + 1);
    cout << dp[n] << '\n';
    return 0;
}
