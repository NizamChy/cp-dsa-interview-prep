/*
 * Problem : Keyboard (Sheet 9 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223207/problem/E
 * Source  : Assiut newcomers Sheet #9 (general medium)
 * Idea    : Find each typed char in the keyboard string and shift back by one position (opposite to the hand shift).
 * Time    : O(len * 30)
 * Tags    : implementation, strings
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    const string kb = "qwertyuiopasdfghjkl;zxcvbnm,./";
    char dir;
    string s;
    cin >> dir >> s;
    int shift = (dir == 'R') ? -1 : 1;  // hands moved right -> real key is to the left
    for (char &c : s) c = kb[kb.find(c) + shift];
    cout << s << '\n';
    return 0;
}
