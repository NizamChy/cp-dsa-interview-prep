/*
 * Problem : Five in One (Sheet 5 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/O
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : Five small functions: max, min, count primes (trial division), count palindromes (reverse digits),
 *           and the value with the most divisors (ties broken by the larger value).
 * Time    : O(N * sqrt(A))
 * Tags    : functions, math, primes, divisors, palindrome
 */
#include <bits/stdc++.h>
using namespace std;

int getMax(const vector<int> &a) { return *max_element(a.begin(), a.end()); }

int getMin(const vector<int> &a) { return *min_element(a.begin(), a.end()); }

bool isPrime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int countPrimes(const vector<int> &a) {
    int c = 0;
    for (int x : a) c += isPrime(x);
    return c;
}

bool isPalindrome(int x) {
    int r = 0, t = x;
    while (t > 0) {
        r = r * 10 + t % 10;
        t /= 10;
    }
    return r == x;
}

int countPalindromes(const vector<int> &a) {
    int c = 0;
    for (int x : a) c += isPalindrome(x);
    return c;
}

int countDivisors(int x) {
    int c = 0;
    for (int d = 1; d * d <= x; d++)
        if (x % d == 0) c += (d * d == x) ? 1 : 2;
    return c;
}

int mostDivisors(const vector<int> &a) {
    int best = a[0];
    for (int x : a) {
        int cx = countDivisors(x), cb = countDivisors(best);
        if (cx > cb || (cx == cb && x > best)) best = x;
    }
    return best;
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    cout << "The maximum number : " << getMax(a) << '\n';
    cout << "The minimum number : " << getMin(a) << '\n';
    cout << "The number of prime numbers : " << countPrimes(a) << '\n';
    cout << "The number of palindrome numbers : " << countPalindromes(a) << '\n';
    cout << "The number that has the maximum number of divisors : " << mostDivisors(a) << '\n';
    return 0;
}
