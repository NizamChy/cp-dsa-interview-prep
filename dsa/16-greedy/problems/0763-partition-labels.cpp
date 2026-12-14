/*
 * Problem : Partition Labels (LeetCode 763)
 * Link    : https://leetcode.com/problems/partition-labels/
 * Pattern : Greedy / interval merging
 * Level   : Medium
 *
 * Task    : Cut the string into as many pieces as possible so each letter lives in only one piece; return piece sizes.
 * Idea    : Record the last index of every letter. Scan, extending the current piece's end to the last
 *           occurrence of each letter seen. When i reaches that end, nothing inside the piece appears later,
 *           so cutting here is safe; cutting as early as possible maximises the number of pieces.
 *           (Each letter is an interval [first, last]; the pieces are the merged overlapping intervals.)
 * Time    : O(n)      Space : O(1) (26 letters)
 * Pitfalls: Update end with max, not assignment. Single character.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> partitionLabels(string s) {
        int last[26] = {};
        for (int i = 0; i < (int)s.size(); ++i) last[s[i] - 'a'] = i;
        vector<int> sizes;
        int start = 0, stop = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            stop = max(stop, last[s[i] - 'a']);
            if (i == stop) {
                sizes.push_back(stop - start + 1);
                start = i + 1;
            }
        }
        return sizes;
    }
};

int main() {
    Solution s;
    assert((s.partitionLabels("ababcbacadefegdehijhklij") == vector<int>{9, 7, 8}));
    assert((s.partitionLabels("eccbbbbdec") == vector<int>{10}));
    assert((s.partitionLabels("a") == vector<int>{1}));          // edge: one letter
    assert((s.partitionLabels("abc") == vector<int>{1, 1, 1}));
    cout << "0763-partition-labels: OK\n";
}
