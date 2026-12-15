/*
 * Problem : Min Cost String (Sheet 4 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/Y
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Cost between two fixed letters a..b is at least |c(a)-c(b)| and is reached iff the '?' costs move
 *           monotonically between them; greedily pick the smallest letter whose cost stays in [prev, next fixed].
 *           Leading/trailing '?' runs must copy the neighbour's cost (cost 0 extra); all-'?' becomes all 'a'.
 * Time    : O(26 * |S|)
 * Tags    : strings, greedy, constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    long long cost[26];
    for (auto &x : cost) cin >> x;
    int n = s.size();
    // nxt[i] = index of the first fixed letter at position >= i, or -1
    vector<int> nxt(n + 1, -1);
    for (int i = n - 1; i >= 0; i--) nxt[i] = (s[i] != '?') ? i : nxt[i + 1];
    for (int i = 0; i < n; i++) {
        if (s[i] != '?') continue;
        bool hasPrev = i > 0;  // s[i-1] is already fixed or filled
        int r = nxt[i];
        long long lo, hi;
        if (!hasPrev && r == -1) { s[i] = 'a'; continue; }
        if (!hasPrev) lo = hi = cost[s[r] - 'a'];
        else if (r == -1) lo = hi = cost[s[i - 1] - 'a'];
        else {
            lo = min(cost[s[i - 1] - 'a'], cost[s[r] - 'a']);
            hi = max(cost[s[i - 1] - 'a'], cost[s[r] - 'a']);
        }
        for (int c = 0; c < 26; c++)
            if (cost[c] >= lo && cost[c] <= hi) { s[i] = 'a' + c; break; }
    }
    long long total = 0;
    for (int i = 1; i < n; i++) total += llabs(cost[s[i] - 'a'] - cost[s[i - 1] - 'a']);
    cout << total << '\n' << s << '\n';
    return 0;
}
