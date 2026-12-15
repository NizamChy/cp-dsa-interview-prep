/*
 * Problem : Hussien and Arrays 2 (Sheet 10 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/W
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Max j - i with A[i] <= A[j]. Build prefix minimums and suffix maximums (both
 *           monotone), then two pointers: if prefMin[i] <= sufMax[j], record j - i and move j,
 *           otherwise move i. i = j always works, so the answer is at least 0.
 * Time    : O(N)
 * Tags    : two pointers, prefix min, arrays
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    vector<long long> preMin(n), sufMax(n);
    preMin[0] = a[0];
    for (int i = 1; i < n; i++) preMin[i] = min(preMin[i - 1], a[i]);
    sufMax[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) sufMax[i] = max(sufMax[i + 1], a[i]);

    int i = 0, j = 0, best = 0;
    while (i < n && j < n) {
        if (preMin[i] <= sufMax[j]) { best = max(best, j - i); j++; }
        else i++;
    }
    cout << best << '\n';
    return 0;
}
