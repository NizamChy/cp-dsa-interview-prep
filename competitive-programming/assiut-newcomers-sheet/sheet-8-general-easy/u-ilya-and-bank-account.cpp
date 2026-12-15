/*
 * Problem : Ilya and Bank Account (Sheet 8 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/U
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Only three candidates: keep n, drop the last digit (n / 10), or drop the digit before
 *           last ((n / 100) * 10 + n % 10). C++ truncation keeps the sign right for negatives.
 * Time    : O(1)
 * Tags    : math, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    long long dropLast = n / 10;
    long long dropBeforeLast = (n / 100) * 10 + n % 10;
    cout << max({n, dropLast, dropBeforeLast}) << '\n';
    return 0;
}
