/*
 * Problem : Clean Code (Sheet 4 Z)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/Z
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Scan line by line with an "inside block comment" flag: outside, a double slash drops the rest
 *           of the line and slash-star opens a block; inside, only star-slash matters. Skip blank results.
 * Time    : O(total length)
 * Tags    : strings, parsing, implementation
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    bool inBlock = false;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        string out;
        for (size_t i = 0; i < line.size(); i++) {
            if (inBlock) {
                if (line[i] == '*' && i + 1 < line.size() && line[i + 1] == '/') {
                    inBlock = false;
                    i++;
                }
            } else if (line[i] == '/' && i + 1 < line.size() && line[i + 1] == '/') {
                break;  // single-line comment: drop the rest
            } else if (line[i] == '/' && i + 1 < line.size() && line[i + 1] == '*') {
                inBlock = true;
                i++;
            } else {
                out += line[i];
            }
        }
        if (out.find_first_not_of(" \t") != string::npos) cout << out << '\n';
    }
    return 0;
}
