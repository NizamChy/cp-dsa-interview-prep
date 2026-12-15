/*
 * Problem : Print Recursion (Sheet 7 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/A
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : Print once, then recurse on n-1 until n reaches 0.
 * Time    : O(n)
 * Tags    : recursion
 */
#include <bits/stdc++.h>
using namespace std;

void say(int n) {
    if (n == 0) return;
    cout << "I love Recursion\n";
    say(n - 1);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    say(n);
}
