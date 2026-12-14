/*
 * Problem : Edit Distance (LeetCode 72)
 * Link    : https://leetcode.com/problems/edit-distance/
 * Pattern : Dynamic Programming (2D) / two-sequence DP
 * Level   : Medium
 *
 * Task    : Fewest single-character inserts, deletes or substitutions turning word1 into word2 (Levenshtein).
 * Idea    : D(i, j) for prefixes. If a[i-1] == b[j-1], D(i, j) = D(i-1, j-1). Otherwise
 *           1 + min(D(i-1, j) [delete], D(i, j-1) [insert], D(i-1, j-1) [replace]).
 *           D(i, 0) = i, D(0, j) = j. Rolling one row: keep the old diagonal in a variable.
 * Time    : O(n * m)      Space : O(m)
 * Pitfalls: Base row/column are i and j, not 0. With one row, D(i-1, j-1) gets overwritten - save it first.
 *           Reconstructing the edit script needs the full table (or Hirschberg for O(m) space).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size(), m = word2.size();
        vector<int> d(m + 1);
        iota(d.begin(), d.end(), 0);  // row 0: j inserts
        for (int i = 1; i <= n; ++i) {
            int diag = d[0];          // D(i-1, 0)
            d[0] = i;
            for (int j = 1; j <= m; ++j) {
                int up = d[j];        // D(i-1, j)
                if (word1[i - 1] == word2[j - 1]) d[j] = diag;
                else d[j] = 1 + min({up, d[j - 1], diag});
                diag = up;
            }
        }
        return d[m];
    }
};

int main() {
    Solution s;
    assert(s.minDistance("horse", "ros") == 3);
    assert(s.minDistance("intention", "execution") == 5);
    assert(s.minDistance("", "abc") == 3);       // edge: empty source
    assert(s.minDistance("abc", "") == 3);
    assert(s.minDistance("abc", "abc") == 0);
    assert(s.minDistance("kitten", "sitting") == 3);
    cout << "0072-edit-distance: OK\n";
}
