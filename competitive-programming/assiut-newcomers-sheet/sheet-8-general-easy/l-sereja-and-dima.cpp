/*
 * Problem : Sereja and Dima (Sheet 8 L)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/L
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Two pointers on the ends; each turn take the larger end card and add it to the
 *           current player's score, alternating players.
 * Time    : O(n)
 * Tags    : greedy, two pointers, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    int score[2] = {0, 0};
    int l = 0, r = n - 1, turn = 0;
    while (l <= r) {
        if (a[l] > a[r]) score[turn] += a[l++];
        else score[turn] += a[r--];
        turn ^= 1;
    }
    cout << score[0] << ' ' << score[1] << '\n';
    return 0;
}
