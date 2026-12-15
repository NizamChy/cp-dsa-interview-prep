/*
 * Problem : Launch of Collider (Sheet 9 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/H
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Only an adjacent pair R followed by L can collide first; they meet after (x[i+1]-x[i])/2. Take the minimum.
 * Time    : O(n)
 * Tags    : implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    vector<long long> x(n);
    for (auto &v : x) cin >> v;
    long long best = -1;
    for (int i = 0; i + 1 < n; i++)
        if (s[i] == 'R' && s[i + 1] == 'L') {
            long long t = (x[i + 1] - x[i]) / 2;
            if (best == -1 || t < best) best = t;
        }
    cout << best << '\n';
    return 0;
}
