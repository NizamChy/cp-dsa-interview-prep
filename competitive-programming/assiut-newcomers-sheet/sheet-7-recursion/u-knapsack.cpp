/*
 * Problem : Knapsack (Sheet 7 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/U
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : For each item, either skip it or take it if it fits, and keep the better result; memoize on (item, remaining capacity).
 * Time    : O(N*W)
 * Tags    : recursion, dp, knapsack
 */
#include <bits/stdc++.h>
using namespace std;

int n, W, w[25], v[25];
int memo[25][105];

int best(int i, int cap) {
    if (i == n) return 0;
    int &res = memo[i][cap];
    if (res != -1) return res;
    res = best(i + 1, cap);                                         // skip item i
    if (w[i] <= cap) res = max(res, v[i] + best(i + 1, cap - w[i])); // take item i
    return res;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> W;
    for (int i = 0; i < n; i++) cin >> w[i] >> v[i];
    memset(memo, -1, sizeof memo);
    cout << best(0, W) << '\n';
}
