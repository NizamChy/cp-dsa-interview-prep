/*
 * Problem : Stars Drawing (Easy Edition) (Sheet 9 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/K
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Place at every '*' the biggest star that fits (min run of '*' in 4 directions). Then check every '*' got covered; else -1.
 * Time    : O(n * m * (n + m))
 * Tags    : greedy, implementation, 2d arrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (auto &r : g) cin >> r;
    vector<vector<bool>> cov(n, vector<bool>(m, false));
    vector<array<int, 3>> stars;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] != '*') continue;
            // grow the star while all four ray ends are '*'
            int s = 0;
            while (true) {
                int k = s + 1;
                if (i - k < 0 || i + k >= n || j - k < 0 || j + k >= m) break;
                if (g[i - k][j] != '*' || g[i + k][j] != '*' || g[i][j - k] != '*' || g[i][j + k] != '*') break;
                s = k;
            }
            if (s == 0) continue;
            stars.push_back({i + 1, j + 1, s});
            cov[i][j] = true;
            for (int k = 1; k <= s; k++)
                cov[i - k][j] = cov[i + k][j] = cov[i][j - k] = cov[i][j + k] = true;
        }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (g[i][j] == '*' && !cov[i][j]) { cout << -1 << '\n'; return 0; }
    cout << stars.size() << '\n';
    for (auto &s : stars) cout << s[0] << ' ' << s[1] << ' ' << s[2] << '\n';
    return 0;
}
