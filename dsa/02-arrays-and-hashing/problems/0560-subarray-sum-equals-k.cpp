/*
 * Problem : Subarray Sum Equals K (LeetCode 560)
 * Link    : https://leetcode.com/problems/subarray-sum-equals-k/
 * Pattern : Arrays & Hashing (prefix sum + hash map)
 * Level   : Medium
 *
 * Task    : Count the contiguous, non-empty slices of an integer array whose elements sum to k.
 * Idea    : sum(i..j) = prefix[j+1] - prefix[i]. So for each prefix P we need the number of earlier
 *           prefixes equal to P - k. Keep a hash map prefix -> occurrences, seeded with {0: 1} for the
 *           empty prefix. Brute force over all (i, j) is O(n^2). A sliding window does NOT work because
 *           values can be negative, so the window sum is not monotonic.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Forgetting the {0: 1} seed (misses slices starting at index 0); negative numbers and
 *           k = 0; look up before inserting the current prefix so the empty slice isn't counted.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> seen{{0, 1}};
        long long prefix = 0;
        int total = 0;
        for (int x : nums) {
            prefix += x;
            auto it = seen.find(prefix - k);
            if (it != seen.end()) total += it->second;
            seen[prefix]++;
        }
        return total;
    }
};

int main() {
    Solution s;
    { vector<int> a{1, 1, 1}; assert(s.subarraySum(a, 2) == 2); }
    { vector<int> a{1, 2, 3}; assert(s.subarraySum(a, 3) == 2); }          // [1,2] and [3]
    { vector<int> a{1, -1, 0}; assert(s.subarraySum(a, 0) == 3); }         // [1,-1], [0], [1,-1,0]
    { vector<int> a{5}; assert(s.subarraySum(a, 4) == 0); }                // single, no match
    { vector<int> a{0, 0, 0}; assert(s.subarraySum(a, 0) == 6); }          // all 6 slices
    cout << "0560-subarray-sum-equals-k: OK\n";
}
