/*
 * Problem : Decoding (Sheet 8 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223206/problem/Z
 * Source  : Assiut newcomers Sheet #8 (general easy)
 * Idea    : Undo the encoding backwards: the last encoded letter was removed from a 1-letter word,
 *           so rebuild by inserting letters from the end of s at the median index len / 2.
 * Time    : O(n^2)  (n <= 2000)
 * Tags    : strings, implementation, simulation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    string word;
    for (int i = n - 1; i >= 0; i--) {
        // after inserting, word length is len + 1 and its median index is len / 2
        word.insert(word.begin() + word.size() / 2, s[i]);
    }
    cout << word << '\n';
    return 0;
}
