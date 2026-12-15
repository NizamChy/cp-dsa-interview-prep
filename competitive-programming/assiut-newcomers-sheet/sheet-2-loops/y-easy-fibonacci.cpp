/*
 * Problem : Easy Fibonacci (Sheet 2 Y)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/Y
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Keep the last two terms and slide them forward N times, starting from 0 and 1.
 * Time    : O(N)
 * Tags    : loops, fibonacci
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        cout << a << ' ';
        long long c = a + b;
        a = b;
        b = c;
    }
    cout << '\n';
    return 0;
}
