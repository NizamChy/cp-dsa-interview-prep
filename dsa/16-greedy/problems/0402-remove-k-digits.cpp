/*
 * Problem : Remove K Digits (LeetCode 402)
 * Link    : https://leetcode.com/problems/remove-k-digits/
 * Pattern : Greedy / monotonic stack
 * Level   : Medium
 *
 * Task    : Delete exactly k digits from a numeric string so the remaining number is as small as possible.
 * Idea    : Numbers of equal length compare by their first differing digit, so the leftmost digits matter
 *           most. If a digit is larger than the one after it, deleting it lowers an earlier position - that
 *           beats any later improvement (exchange argument). Keep a non-decreasing stack: pop while the top
 *           is bigger than the incoming digit and deletions remain. Leftover k: drop from the end (the stack
 *           is non-decreasing, so the largest digits are last). Brute force: C(n, k) choices.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Strip leading zeros; an empty result must be "0". Deletions may remain after the scan.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string removeKdigits(string num, int k) {
        string st;  // used as a stack
        for (char d : num) {
            while (k > 0 && !st.empty() && st.back() > d) { st.pop_back(); --k; }
            st.push_back(d);
        }
        while (k > 0 && !st.empty()) { st.pop_back(); --k; }
        size_t nz = st.find_first_not_of('0');
        return nz == string::npos ? "0" : st.substr(nz);
    }
};

int main() {
    Solution s;
    assert(s.removeKdigits("1432219", 3) == "1219");
    assert(s.removeKdigits("10200", 1) == "200");    // leading zeros stripped
    assert(s.removeKdigits("10", 2) == "0");         // edge: everything removed
    assert(s.removeKdigits("9", 1) == "0");
    assert(s.removeKdigits("12345", 2) == "123");    // increasing: drop from the end
    assert(s.removeKdigits("112", 1) == "11");
    cout << "0402-remove-k-digits: OK\n";
}
