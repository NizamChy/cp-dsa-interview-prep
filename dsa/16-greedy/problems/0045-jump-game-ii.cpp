/*
 * Problem : Jump Game II (LeetCode 45)
 * Link    : https://leetcode.com/problems/jump-game-ii/
 * Pattern : Greedy / implicit BFS
 * Level   : Medium
 *
 * Task    : Same jumps as Jump Game (the end is guaranteed reachable); return the fewest jumps to the last index.
 * Idea    : BFS by levels without a queue. Level k = the contiguous block of indices reachable with exactly
 *           k jumps, [start, end]. Scanning that block, the farthest i + nums[i] is the end of level k+1.
 *           Why it's optimal: BFS levels are shortest distances, and the blocks are contiguous because you
 *           can always jump shorter. O(n^2) DP over "min jumps to i" is unnecessary.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Loop to n-2 (not n-1): reaching the last index needs no further jump. n == 1 -> 0.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int jump(vector<int>& nums) {
        int jumps = 0, levelEnd = 0, farthest = 0;
        for (int i = 0; i + 1 < (int)nums.size(); ++i) {
            farthest = max(farthest, i + nums[i]);
            if (i == levelEnd) {  // finished scanning the current level
                ++jumps;
                levelEnd = farthest;
            }
        }
        return jumps;
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 3, 1, 1, 4}; assert(s.jump(a) == 2); }  // 0 -> 1 -> 4
    { vector<int> a{2, 3, 0, 1, 4}; assert(s.jump(a) == 2); }
    { vector<int> a{0}; assert(s.jump(a) == 0); }              // edge: already there
    { vector<int> a{1, 2, 3}; assert(s.jump(a) == 2); }
    { vector<int> a{1, 1, 1, 1}; assert(s.jump(a) == 3); }
    cout << "0045-jump-game-ii: OK\n";
}
