/*
 * Problem : Two Sum (LeetCode 1)
 * Link    : https://leetcode.com/problems/two-sum/
 * Pattern : Arrays & Hashing
 * Level   : Easy
 *
 * Task    : Return the indices of the two different positions whose values add up to the target
 *           (exactly one such pair exists).
 * Idea    : Brute force tries every pair in O(n^2). Instead walk once and remember value -> index
 *           in a hash map; for each x look up target - x among the values seen so far. Checking
 *           before inserting stops x from pairing with itself.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Same element used twice (target = 2x with a single x); duplicates like [3,3];
 *           negative numbers (so no early break on sorted assumptions).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> indexOf;  // value -> index
        for (int i = 0; i < (int)nums.size(); i++) {
            auto it = indexOf.find(target - nums[i]);
            if (it != indexOf.end()) return {it->second, i};
            indexOf[nums[i]] = i;
        }
        return {};
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 7, 11, 15}; assert((s.twoSum(a, 9) == vector<int>{0, 1})); }
    { vector<int> a{3, 2, 4}; assert((s.twoSum(a, 6) == vector<int>{1, 2})); }
    { vector<int> a{3, 3}; assert((s.twoSum(a, 6) == vector<int>{0, 1})); }          // duplicates
    { vector<int> a{-3, 4, 3, 90}; assert((s.twoSum(a, 0) == vector<int>{0, 2})); }  // negatives
    cout << "0001-two-sum: OK\n";
}
