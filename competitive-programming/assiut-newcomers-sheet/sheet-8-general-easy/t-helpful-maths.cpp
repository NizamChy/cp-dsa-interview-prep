/*
 * Problem : Helpful Maths (Sheet 8 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/T
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Pull the digits out (every other character), sort them, and join them back with '+'.
 * Time    : O(n log n)
 * Tags    : strings, sorting
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string digits;
    for (char c : s)
        if (c != '+') digits += c;
    sort(digits.begin(), digits.end());

    for (size_t i = 0; i < digits.size(); i++) {
        if (i) cout << '+';
        cout << digits[i];
    }
    cout << '\n';
    return 0;
}
