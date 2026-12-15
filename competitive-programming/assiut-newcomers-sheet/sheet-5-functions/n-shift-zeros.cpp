/*
 * Problem : Shift Zeros (Sheet 5 N)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/N
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : A function writes the non-zero values in their original order, then fills the remaining slots with 0.
 * Time    : O(N)
 * Tags    : functions, arrays, two pointers
 */
#include <bits/stdc++.h>
using namespace std;

void shiftZeros(vector<int> &a) {
    size_t w = 0;
    for (size_t i = 0; i < a.size(); i++)
        if (a[i] != 0) a[w++] = a[i];
    while (w < a.size()) a[w++] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &v : a) cin >> v;
    shiftZeros(a);
    for (int v : a) cout << v << ' ';
    cout << '\n';
    return 0;
}
