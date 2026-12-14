/*
 * Problem : String to Integer (atoi) (LeetCode 8)
 * Link    : https://leetcode.com/problems/string-to-integer-atoi/
 * Pattern : Strings (parsing state machine) + overflow
 * Level   : Medium
 *
 * Task    : Parse a 32-bit signed integer from the start of a string: skip leading spaces, read
 *           an optional sign, read digits until the first non-digit, and clamp to the int range.
 * Idea    : The rules form a tiny state machine (spaces -> sign -> digits -> stop), so one
 *           left-to-right pass is enough. Overflow is the real test: before r = r * 10 + d,
 *           check r > (INT_MAX - d) / 10; if so, the true value exceeds INT_MAX and we clamp to
 *           INT_MAX or INT_MIN by sign. Clamping -2147483648 works because |INT_MIN| = INT_MAX + 1
 *           is "too big" and maps to INT_MIN anyway.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: "+-12" is 0; leading zeros; letters before digits ("words 987" is 0); only ' ' is
 *           whitespace here; empty string.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int myAtoi(string s) {
        int i = 0, n = s.size();
        while (i < n && s[i] == ' ') ++i;
        int sign = 1;
        if (i < n && (s[i] == '+' || s[i] == '-')) {
            if (s[i] == '-') sign = -1;
            ++i;
        }
        int r = 0;
        while (i < n && isdigit(static_cast<unsigned char>(s[i]))) {
            int d = s[i] - '0';
            if (r > (INT_MAX - d) / 10) return sign == 1 ? INT_MAX : INT_MIN;
            r = r * 10 + d;
            ++i;
        }
        return sign * r;
    }
};

int main() {
    Solution s;
    assert(s.myAtoi("42") == 42);
    assert(s.myAtoi("   -042") == -42);
    assert(s.myAtoi("1337c0d3") == 1337);
    assert(s.myAtoi("0-1") == 0);
    assert(s.myAtoi("words and 987") == 0);
    assert(s.myAtoi("-91283472332") == INT_MIN);      // clamp low
    assert(s.myAtoi("2147483648") == INT_MAX);        // clamp high
    assert(s.myAtoi("2147483647") == INT_MAX);        // exactly fits
    assert(s.myAtoi("-2147483648") == INT_MIN);       // exactly fits
    assert(s.myAtoi("") == 0);                        // edge
    assert(s.myAtoi("+-12") == 0);
    assert(s.myAtoi("   +0 123") == 0);
    cout << "0008-string-to-integer-atoi: OK\n";
}
