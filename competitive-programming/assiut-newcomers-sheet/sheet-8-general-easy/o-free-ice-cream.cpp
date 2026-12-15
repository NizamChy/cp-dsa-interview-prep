/*
 * Problem : Free Ice Cream (Sheet 8 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/O
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Simulate the queue: '+' adds packs, '-' subtracts only if enough, otherwise count a
 *           distressed kid. Stock can reach ~1e12, so use long long.
 * Time    : O(n)
 * Tags    : implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    int distressed = 0;
    for (int i = 0; i < n; i++) {
        char op;
        long long d;
        cin >> op >> d;
        if (op == '+') x += d;
        else if (x >= d) x -= d;
        else distressed++;
    }
    cout << x << ' ' << distressed << '\n';
    return 0;
}
