/*
 * Problem : Bear and Big Brother (Sheet 8 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/D
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Simulate year by year (a *= 3, b *= 2) until a > b; with a, b <= 10 it takes at most 6 years.
 * Time    : O(log(b/a))
 * Tags    : simulation, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    int years = 0;
    while (a <= b) {
        a *= 3;
        b *= 2;
        years++;
    }
    cout << years << '\n';
    return 0;
}
