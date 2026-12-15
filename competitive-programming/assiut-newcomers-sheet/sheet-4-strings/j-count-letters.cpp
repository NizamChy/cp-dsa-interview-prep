/*
 * Problem : Count Letters (Sheet 4 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/J
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Frequency array of 26 counters, then print the letters that appear in alphabetical order.
 * Time    : O(|S|)
 * Tags    : strings, frequency array
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // |S| up to 1e7 with 64 MB: count while reading, never store the string
    long long cnt[26] = {};
    int c;
    while ((c = getchar()) != EOF)
        if (c >= 'a' && c <= 'z') cnt[c - 'a']++;
    for (int i = 0; i < 26; i++)
        if (cnt[i]) printf("%c : %lld\n", 'a' + i, cnt[i]);
    return 0;
}
