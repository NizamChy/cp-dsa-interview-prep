/*
 * Problem : Fraction (Sheet 9 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/Z
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : The answer is lcm(a1,a2) / gcd(b1,b2); it is already irreducible because both inputs are.
 * Time    : O(log)
 * Tags    : math, number theory, gcd, lcm
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // read the whole line and pull out the 4 numbers (robust to spaces around '/')
    string all, line;
    while (getline(cin, line)) all += line + ' ';
    for (char &c : all)
        if (!isdigit((unsigned char)c)) c = ' ';
    stringstream ss(all);
    long long a1, b1, a2, b2;
    ss >> a1 >> b1 >> a2 >> b2;
    long long num = a1 / __gcd(a1, a2) * a2;
    long long den = __gcd(b1, b2);
    cout << num << '/' << den << '\n';
    return 0;
}
