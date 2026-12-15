/*
 * Problem : The New Year: Meeting Friends (Sheet 8 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/M
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Meeting at the median point is optimal; total distance is then max - min.
 * Time    : O(1)
 * Tags    : math, median
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, c;
    cin >> a >> b >> c;
    cout << max({a, b, c}) - min({a, b, c}) << '\n';
    return 0;
}
