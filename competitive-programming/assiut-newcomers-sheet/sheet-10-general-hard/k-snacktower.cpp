/*
 * Problem : Snacktower (Sheet 10 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/K
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : Remember which sizes have fallen and keep a pointer `need` to the biggest size not
 *           yet placed. Each day, while `need` has already fallen, place it and decrement.
 * Time    : O(n)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<bool> fallen(n + 2, false);
    int need = n;
    string out;
    for (int day = 0; day < n; day++) {
        int x;
        cin >> x;
        fallen[x] = true;
        bool first = true;
        while (need >= 1 && fallen[need]) {
            if (!first) out += ' ';
            out += to_string(need);
            first = false;
            need--;
        }
        out += '\n';
    }
    cout << out;
    return 0;
}
