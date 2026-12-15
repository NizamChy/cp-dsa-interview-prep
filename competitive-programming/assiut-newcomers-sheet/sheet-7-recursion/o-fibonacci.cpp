/*
 * Problem : Fibonacci (Sheet 7 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223339/problem/O
 * Source  : Assiut newcomers Sheet #7 (recursion)
 * Idea    : The sequence starts 0, 1 (fib(1)=0, fib(2)=1), and fib(n) = fib(n-1) + fib(n-2). Plain recursion is fast enough for n <= 30.
 * Time    : O(phi^n), about 1e6 calls for n = 30
 * Tags    : recursion, fibonacci
 */
#include <bits/stdc++.h>
using namespace std;

int fib(int n) {
    if (n == 1) return 0;
    if (n == 2) return 1;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    cout << fib(n) << '\n';
}
