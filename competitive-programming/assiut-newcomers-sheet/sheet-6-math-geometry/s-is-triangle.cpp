/*
 * Problem : Is Triangle (Sheet 6 S)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/S
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Valid iff every side is strictly less than the sum of the other two; area by Heron's formula.
 * Time    : O(1)
 * Tags    : geometry
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, c;
    cin >> a >> b >> c;
    if (a + b > c && a + c > b && b + c > a) {
        double s = (a + b + c) / 2.0;
        double area = sqrt(s * (s - a) * (s - b) * (s - c));
        cout << "Valid\n" << fixed << setprecision(6) << area << "\n";
    } else {
        cout << "Invalid\n";
    }
}
