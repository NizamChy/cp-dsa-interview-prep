/*
 * Problem : Encrypt & Decrypt Message (Sheet 4 W)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/W
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Build a 256-entry lookup table from Original to Key (or Key to Original for decryption)
 *           and map every character; characters outside the table stay unchanged.
 * Time    : O(|S|)
 * Tags    : strings, mapping, cipher
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const string key = "PgEfTYaWGHjDAmxQqFLRpCJBownyUKZXkbvzIdshurMilNSVOtec#@_!=.+-*/";
    const string original = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int q;
    string s;
    cin >> q >> s;
    const string &from = (q == 1 ? original : key);
    const string &to = (q == 1 ? key : original);
    char mp[256];
    for (int i = 0; i < 256; i++) mp[i] = (char)i;
    for (size_t i = 0; i < from.size(); i++) mp[(unsigned char)from[i]] = to[i];
    for (char &c : s) c = mp[(unsigned char)c];
    cout << s << '\n';
    return 0;
}
