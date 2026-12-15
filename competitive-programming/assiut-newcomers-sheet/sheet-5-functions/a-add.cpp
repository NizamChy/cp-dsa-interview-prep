/*
 * Problem : Add (Sheet 5 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/A
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : A function add(x, y) returns the sum.
 * Time    : O(1)
 * Tags    : functions, math
 */
#include <bits/stdc++.h>
using namespace std;

long long add(long long x, long long y) {
    return x + y;
}

int main() {
    long long x, y;
    cin >> x >> y;
    cout << add(x, y) << '\n';
    return 0;
}
