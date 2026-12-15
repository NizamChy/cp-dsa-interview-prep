/*
 * Problem : Coins (Sheet 10 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/I
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Only 3! = 6 orders exist. Try each order (lightest first) and keep the one that
 *           agrees with all three weighings; if none does, the results are contradictory.
 * Time    : O(1)
 * Tags    : brute force, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string w[3];
    for (auto &s : w) cin >> s;

    string order = "ABC";
    do {
        // rank[c] = position of coin c in increasing order of weight
        int rank[3];
        for (int i = 0; i < 3; i++) rank[order[i] - 'A'] = i;
        bool ok = true;
        for (auto &s : w) {
            int l = rank[s[0] - 'A'], r = rank[s[2] - 'A'];
            if ((s[1] == '>') != (l > r)) ok = false;
        }
        if (ok) { cout << order << '\n'; return 0; }
    } while (next_permutation(order.begin(), order.end()));
    cout << "Impossible\n";
    return 0;
}
