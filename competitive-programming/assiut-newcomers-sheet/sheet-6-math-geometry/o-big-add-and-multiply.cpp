/*
 * Problem : Big Add and Multiply (Sheet 6 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/O
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : N has up to 10^4 digits: schoolbook addition of 9999 and multiplication by the small number 9999, digit by digit with a carry.
 * Time    : O(|N|)
 * Tags    : math, big numbers, implementation
 */
#include <bits/stdc++.h>
using namespace std;

// big number (decimal string) + small non-negative number
string addSmall(const string &n, long long k) {
    string r;
    long long carry = k;
    for (int i = (int)n.size() - 1; i >= 0; i--) {
        carry += n[i] - '0';
        r += char('0' + carry % 10);
        carry /= 10;
    }
    while (carry) r += char('0' + carry % 10), carry /= 10;
    reverse(r.begin(), r.end());
    return r;
}

// big number (decimal string) * small non-negative number
string mulSmall(const string &n, long long k) {
    string r;
    long long carry = 0;
    for (int i = (int)n.size() - 1; i >= 0; i--) {
        carry += (long long)(n[i] - '0') * k;
        r += char('0' + carry % 10);
        carry /= 10;
    }
    while (carry) r += char('0' + carry % 10), carry /= 10;
    while (r.size() > 1 && r.back() == '0') r.pop_back();  // strip leading zeros
    reverse(r.begin(), r.end());
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string n;
    cin >> n;
    cout << addSmall(n, 9999) << "\n" << mulSmall(n, 9999) << "\n";
}
