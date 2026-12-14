/*
 * Problem : String Compression (LeetCode 443)
 * Link    : https://leetcode.com/problems/string-compression/
 * Pattern : Strings (two pointers, in-place run-length encoding)
 * Level   : Medium
 *
 * Task    : Run-length encode an array of characters in place (a run of length 1 is just the
 *           character, longer runs are the character followed by the digits of the length) and
 *           return the new length.
 * Idea    : A read pointer finds each run [i, j); a write pointer appends the character and, if
 *           the run is longer than 1, its decimal digits. Writing is safe in place because a run
 *           of length L >= 2 needs 1 + digits(L) <= L cells, so the writer never passes the
 *           reader and never overwrites characters not read yet.
 * Time    : O(n)      Space : O(1) (the digit string is at most 4 chars)
 * Pitfalls: Runs of 10 or more need several digits; runs of length 1 get no "1"; equal letters
 *           in separate runs ("aabaa") stay separate.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int compress(vector<char>& chars) {
        int n = chars.size(), w = 0;
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && chars[j] == chars[i]) ++j;
            chars[w++] = chars[i];
            int run = j - i;
            if (run > 1)
                for (char d : to_string(run)) chars[w++] = d;
            i = j;
        }
        return w;
    }
};

int main() {
    Solution s;
    auto check = [&](vector<char> in, const string& expected) {
        int len = s.compress(in);
        return string(in.begin(), in.begin() + len) == expected;
    };
    assert(check({'a', 'a', 'b', 'b', 'c', 'c', 'c'}, "a2b2c3"));
    assert(check({'a'}, "a"));                                                       // edge
    assert(check({'a', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b'}, "ab12"));
    assert(check({'a', 'a', 'b', 'a', 'a'}, "a2ba2"));                               // separate runs
    assert(check(vector<char>(100, 'z'), "z100"));
    cout << "0443-string-compression: OK\n";
}
