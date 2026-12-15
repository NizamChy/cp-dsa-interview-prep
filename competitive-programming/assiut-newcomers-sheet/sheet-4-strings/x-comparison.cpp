/*
 * Problem : Comparison (Sheet 4 X)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/X
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Try every split point; with prefix letter counts each candidate (sorted left + sorted right) is built in O(n),
 *           keep the smallest. A 1-letter string cannot be split, so it is printed as is.
 * Time    : O(|S|^2)
 * Tags    : strings, brute force, counting sort
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = s.size();
    if (n < 2) { cout << s << '\n'; return 0; }
    int total[26] = {}, left[26] = {};
    for (char c : s) total[c - 'a']++;
    string best, cur(n, 'a');
    for (int k = 1; k < n; k++) {  // left part = s[0..k-1]
        left[s[k - 1] - 'a']++;
        int p = 0;
        for (int c = 0; c < 26; c++)
            for (int t = 0; t < left[c]; t++) cur[p++] = 'a' + c;
        for (int c = 0; c < 26; c++)
            for (int t = 0; t < total[c] - left[c]; t++) cur[p++] = 'a' + c;
        if (best.empty() || cur < best) best = cur;
    }
    cout << best << '\n';
    return 0;
}
