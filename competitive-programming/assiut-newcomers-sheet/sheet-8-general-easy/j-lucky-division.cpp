/*
 * Problem : Lucky Division (Sheet 8 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/J
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Try every d in 1..n: if d is lucky (only digits 4/7) and divides n, answer YES.
 * Time    : O(n log n)
 * Tags    : brute force, number theory
 */
#include <bits/stdc++.h>
using namespace std;

bool isLucky(int x) {
    while (x > 0) {
        int d = x % 10;
        if (d != 4 && d != 7) return false;
        x /= 10;
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    for (int d = 1; d <= n; d++) {
        if (n % d == 0 && isLucky(d)) {
            cout << "YES\n";
            return 0;
        }
    }
    cout << "NO\n";
    return 0;
}
