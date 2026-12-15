/*
 * Problem : Easter Eggs (Sheet 10 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/T
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Start with "ROYGBIV" (all 7 colors), then keep cycling "GBIV". Any 4 consecutive eggs
 *           stay distinct, including across the wrap-around back to "ROY".
 * Time    : O(n)
 * Tags    : constructive
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string res = "ROYGBIV";
    const string cyc = "GBIV";
    for (int i = 0; res.size() < (size_t)n; i++) res += cyc[i % 4];
    cout << res << '\n';
    return 0;
}
