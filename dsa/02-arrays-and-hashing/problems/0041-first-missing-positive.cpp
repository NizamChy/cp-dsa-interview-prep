/*
 * Problem : First Missing Positive (LeetCode 41)
 * Link    : https://leetcode.com/problems/first-missing-positive/
 * Pattern : Arrays & Hashing (array as its own hash table / cyclic sort)
 * Level   : Hard
 *
 * Task    : Find the smallest positive integer absent from an unsorted array, in O(n) time and
 *           O(1) extra space.
 * Idea    : The answer is in [1, n+1], because n values can cover at most 1..n. A hash set gives O(n)
 *           space; sorting gives O(n log n). Instead use the array itself as the set: swap each value
 *           v in [1, n] into slot v-1 until the current slot holds a value that can't move. Then the
 *           first index i with nums[i] != i+1 gives i+1; if none, the answer is n+1.
 * Time    : O(n) (every swap places one value for good)      Space : O(1)
 * Pitfalls: Duplicates cause infinite swapping unless you check nums[v-1] != v (not just i != v-1);
 *           zeros, negatives and values > n are ignored; all of 1..n present -> n+1.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i])
                std::swap(nums[i], nums[nums[i] - 1]);
        }
        for (int i = 0; i < n; i++)
            if (nums[i] != i + 1) return i + 1;
        return n + 1;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 2, 0}; assert(s.firstMissingPositive(a) == 3); }
    { vector<int> a{3, 4, -1, 1}; assert(s.firstMissingPositive(a) == 2); }
    { vector<int> a{7, 8, 9, 11, 12}; assert(s.firstMissingPositive(a) == 1); }
    { vector<int> a{1, 1}; assert(s.firstMissingPositive(a) == 2); }        // duplicates
    { vector<int> a{1}; assert(s.firstMissingPositive(a) == 2); }           // all present -> n+1
    { vector<int> a{INT_MIN, INT_MAX}; assert(s.firstMissingPositive(a) == 1); }
    cout << "0041-first-missing-positive: OK\n";
}
