/*
 * Problem : Shift Right (Sheet 5 K)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/K
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : Shifting right X times equals rotating by X mod N: element i moves to (i + X) mod N.
 * Time    : O(N)
 * Tags    : functions, arrays, rotation
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> shiftRight(const vector<int> &a, int x) {
    int n = a.size();
    vector<int> res(n);
    for (int i = 0; i < n; i++) res[(i + x) % n] = a[i];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (auto &v : a) cin >> v;
    for (int v : shiftRight(a, x)) cout << v << ' ';
    cout << '\n';
    return 0;
}
