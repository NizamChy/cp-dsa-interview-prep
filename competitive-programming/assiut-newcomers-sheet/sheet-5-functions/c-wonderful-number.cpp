/*
 * Problem : Wonderful Number (Sheet 5 C)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/C
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : One function builds the binary digits, another checks them for palindrome; N must also be odd.
 * Time    : O(log N)
 * Tags    : functions, binary, palindrome
 */
#include <bits/stdc++.h>
using namespace std;

string toBinary(long long n) {
    if (n == 0) return "0";
    string b;
    while (n > 0) {
        b += char('0' + n % 2);
        n /= 2;
    }
    reverse(b.begin(), b.end());
    return b;
}

bool isPalindrome(const string &s) {
    return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

int main() {
    long long n;
    cin >> n;
    bool wonderful = (n % 2 == 1) && isPalindrome(toBinary(n));
    cout << (wonderful ? "YES" : "NO") << '\n';
    return 0;
}
