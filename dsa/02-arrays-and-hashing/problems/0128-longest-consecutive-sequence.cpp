/*
 * Problem : Longest Consecutive Sequence (LeetCode 128)
 * Link    : https://leetcode.com/problems/longest-consecutive-sequence/
 * Pattern : Arrays & Hashing
 * Level   : Medium
 *
 * Task    : Given unsorted integers, find the length of the longest run of values x, x+1, x+2, ...
 *           that are all present (positions do not matter), in linear time.
 * Idea    : Sorting gives O(n log n). For O(n), put everything in a hash set and only start counting
 *           from values that begin a run (x-1 is absent). Each value is then visited at most twice:
 *           once in the outer loop and once while extending the run that contains it.
 * Time    : O(n) average      Space : O(n)
 * Pitfalls: Duplicates (iterate the set, not the array, or a long run of duplicates costs O(n^2));
 *           empty input; x+1 overflowing at INT_MAX (use long long or compare before adding).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> present(nums.begin(), nums.end());
        int best = 0;
        for (int x : present) {
            if (x != INT_MIN && present.count(x - 1)) continue;  // not the start of a run
            int len = 1;
            long long cur = x;
            while (cur < INT_MAX && present.count((int)(cur + 1))) {
                cur++;
                len++;
            }
            best = max(best, len);
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> a{100, 4, 200, 1, 3, 2}; assert(s.longestConsecutive(a) == 4); }
    { vector<int> a{0, 3, 7, 2, 5, 8, 4, 6, 0, 1}; assert(s.longestConsecutive(a) == 9); }
    { vector<int> a{}; assert(s.longestConsecutive(a) == 0); }                    // empty
    { vector<int> a{1, 2, 0, 1}; assert(s.longestConsecutive(a) == 3); }          // duplicates
    { vector<int> a{INT_MAX, INT_MAX - 1, INT_MIN}; assert(s.longestConsecutive(a) == 2); }  // extremes
    cout << "0128-longest-consecutive-sequence: OK\n";
}
