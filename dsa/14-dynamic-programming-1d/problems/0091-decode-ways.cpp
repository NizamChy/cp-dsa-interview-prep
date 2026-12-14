/*
 * Problem : Decode Ways (LeetCode 91)
 * Link    : https://leetcode.com/problems/decode-ways/
 * Pattern : Dynamic Programming (1D)
 * Level   : Medium
 *
 * Task    : Digits encode letters with A=1 ... Z=26. Count how many letter strings a digit string can decode to.
 * Idea    : ways(i) = decodings of the first i digits. The last letter used either 1 digit (valid if it is
 *           not '0') -> ways(i-1), or 2 digits (valid if 10..26) -> ways(i-2). ways(0) = 1 (empty prefix).
 *           Climbing Stairs with validity checks; only two previous values are needed.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: '0' alone is invalid, so "06" -> 0 and "0" -> 0. "10"/"20" are only decodable as a pair.
 *           A leading '0' makes the whole string 0. "27" is NOT a two-digit code.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numDecodings(string s) {
        int n = s.size();
        int prev2 = 1;                      // ways(0)
        int prev1 = s[0] != '0' ? 1 : 0;    // ways(1)
        for (int i = 2; i <= n; ++i) {
            int cur = 0;
            if (s[i - 1] != '0') cur += prev1;
            int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
            if (two >= 10 && two <= 26) cur += prev2;
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
};

int main() {
    Solution s;
    assert(s.numDecodings("12") == 2);     // AB, L
    assert(s.numDecodings("226") == 3);    // BZ, VF, BBF
    assert(s.numDecodings("06") == 0);     // edge: leading zero
    assert(s.numDecodings("0") == 0);
    assert(s.numDecodings("10") == 1);
    assert(s.numDecodings("11106") == 2);  // AAJF, KJF
    assert(s.numDecodings("27") == 1);
    cout << "0091-decode-ways: OK\n";
}
