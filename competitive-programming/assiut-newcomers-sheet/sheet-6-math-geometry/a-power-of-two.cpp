/*
 * Problem : Power Of Two (Sheet 6 A)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/A
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : A power of two has exactly one set bit, so n & (n - 1) == 0.
 * Time    : O(1)
 * Tags    : math, bitmasks
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n;
    cin >> n;
    cout << ((n & (n - 1)) == 0 ? "YES" : "NO") << "\n";
}
