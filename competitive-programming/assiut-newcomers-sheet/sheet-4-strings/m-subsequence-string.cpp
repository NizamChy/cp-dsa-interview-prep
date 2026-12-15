/*
 * Problem : Subsequence String (Sheet 4 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/M
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Greedily match the letters of "hello" in order while scanning S.
 * Time    : O(|S|)
 * Tags    : strings, greedy, subsequence
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, target = "hello";
    cin >> s;
    size_t j = 0;
    for (char c : s)
        if (j < target.size() && c == target[j]) j++;
    cout << (j == target.size() ? "YES" : "NO") << '\n';
    return 0;
}
