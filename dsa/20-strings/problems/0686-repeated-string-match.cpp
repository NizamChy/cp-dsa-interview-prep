/*
 * Problem : Repeated String Match (LeetCode 686)
 * Link    : https://leetcode.com/problems/repeated-string-match/
 * Pattern : Strings (KMP search)
 * Level   : Medium
 *
 * Task    : Find the fewest copies of a, glued together, that contain b as a substring (-1 if
 *           impossible).
 * Idea    : Any occurrence of b starts inside the first copy of a (shifting by |a| gives the
 *           same text). Starting at offset < |a| it ends before |a| - 1 + |b|, so
 *           q = ceil(|b| / |a|) copies or q + 1 copies are enough if any number is. Test those
 *           two with a linear KMP search; if neither contains b, no count ever will.
 * Time    : O(|a| + |b|)      Space : O(|a| + |b|)
 * Pitfalls: b shorter than a still may need 2 copies ("cdab" in "abcd" x 2); characters of b not
 *           in a.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static bool kmpContains(const string& text, const string& pat) {
        int m = pat.size();
        if (m == 0) return true;
        vector<int> pi(m, 0);
        for (int i = 1, k = 0; i < m; ++i) {
            while (k > 0 && pat[i] != pat[k]) k = pi[k - 1];
            if (pat[i] == pat[k]) ++k;
            pi[i] = k;
        }
        for (int i = 0, k = 0; i < (int)text.size(); ++i) {
            while (k > 0 && text[i] != pat[k]) k = pi[k - 1];
            if (text[i] == pat[k]) ++k;
            if (k == m) return true;
        }
        return false;
    }

public:
    int repeatedStringMatch(string a, string b) {
        int q = (b.size() + a.size() - 1) / a.size();
        string text;
        for (int i = 0; i < q; ++i) text += a;
        if (kmpContains(text, b)) return q;
        if (kmpContains(text + a, b)) return q + 1;
        return -1;
    }
};

int main() {
    Solution s;
    assert(s.repeatedStringMatch("abcd", "cdabcdab") == 3);
    assert(s.repeatedStringMatch("a", "aa") == 2);
    assert(s.repeatedStringMatch("a", "a") == 1);             // edge
    assert(s.repeatedStringMatch("abc", "wxyz") == -1);       // impossible
    assert(s.repeatedStringMatch("abc", "cabcabca") == 4);    // needs the extra copy
    assert(s.repeatedStringMatch("abcd", "cdab") == 2);       // b shorter than a
    cout << "0686-repeated-string-match: OK\n";
}
