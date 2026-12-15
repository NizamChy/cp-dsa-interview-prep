/*
 * Problem : URL (Sheet 4 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/T
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Take the text after '?', split it on '&' into key=value pairs, then print the five keys in order.
 * Time    : O(|S|)
 * Tags    : strings, parsing
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string query = s.substr(s.find('?') + 1);
    map<string, string> val;
    stringstream ss(query);
    string part;
    while (getline(ss, part, '&')) {
        size_t eq = part.find('=');
        if (eq == string::npos) continue;
        val[part.substr(0, eq)] = part.substr(eq + 1);
    }
    for (string key : {"username", "pwd", "profile", "role", "key"})
        cout << key << ": " << val[key] << '\n';
    return 0;
}
