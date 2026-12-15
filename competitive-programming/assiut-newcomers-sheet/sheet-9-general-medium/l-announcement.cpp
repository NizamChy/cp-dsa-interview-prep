/*
 * Problem : Announcement ! (Sheet 9 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/L
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Every copy beyond the first of a difficulty must be replaced: answer is n minus the number of distinct values, or -1 if that is 0.
 * Time    : O(n + maxLevel)
 * Tags    : frequency array, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> freq(1000001, 0);
    int extra = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (freq[x]++ > 0) extra++;  // a repeated copy
    }
    cout << (extra == 0 ? -1 : extra) << '\n';
    return 0;
}
