/*
 * Problem : Jump Game (LeetCode 55)
 * Link    : https://leetcode.com/problems/jump-game/
 * Pattern : Greedy
 * Level   : Medium
 *
 * Task    : nums[i] is the longest jump allowed from index i. Starting at index 0, can you reach the last index?
 * Idea    : Track reach = farthest index reachable so far. Every index <= reach is reachable (you can always
 *           jump shorter), so scanning left to right and extending reach with i + nums[i] is exact.
 *           If we ever stand at i > reach, there is a gap nobody can cross. DP "can[i]" is O(n^2); not needed.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: A single element is already at the end (true). Zeros are only fatal if reach can't pass them.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int reach = 0, n = nums.size();
        for (int i = 0; i < n; ++i) {
            if (i > reach) return false;          // gap: index i is unreachable
            reach = max(reach, i + nums[i]);
            if (reach >= n - 1) return true;
        }
        return true;
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 3, 1, 1, 4}; assert(s.canJump(a)); }
    { vector<int> a{3, 2, 1, 0, 4}; assert(!s.canJump(a)); }  // everyone lands on the 0
    { vector<int> a{0}; assert(s.canJump(a)); }               // edge: already at the end
    { vector<int> a{0, 1}; assert(!s.canJump(a)); }
    { vector<int> a{2, 0, 0}; assert(s.canJump(a)); }
    cout << "0055-jump-game: OK\n";
}
