/*
 * Problem : N Times (Sheet 5 H)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/H
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : A function prints the character N times separated by spaces, called once per test case.
 * Time    : O(T * N)
 * Tags    : functions, loops
 */
#include <bits/stdc++.h>
using namespace std;

void printTimes(int n, char c) {
    for (int i = 0; i < n; i++) cout << c << ' ';
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        char c;
        cin >> n >> c;
        printTimes(n, c);
    }
    return 0;
}
