/*
 * Problem : Factorial Digits (Sheet 6 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/P
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : digits(x) = floor(log10(x)) + 1 and log10(N!) = sum of log10(i), accumulated in long double.
 * Time    : O(n)
 * Tags    : math, logarithms
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long double s = 0;
    for (int i = 2; i <= n; i++) s += log10l((long double)i);
    long long digits = (long long)floorl(s) + 1;
    cout << "Number of digits of " << n << "! is " << digits << "\n";
}
