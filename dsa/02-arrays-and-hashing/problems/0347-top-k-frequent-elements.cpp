/*
 * Problem : Top K Frequent Elements (LeetCode 347)
 * Link    : https://leetcode.com/problems/top-k-frequent-elements/
 * Pattern : Arrays & Hashing (bucket sort)
 * Level   : Medium
 *
 * Task    : Return the k values that occur most often (the answer is guaranteed to be unique).
 * Idea    : Count with a hash map. Sorting the distinct values by count is O(n log n); a size-k
 *           min-heap is O(n log k). Better: a frequency is at most n, so drop each value into
 *           bucket[frequency] and read buckets from high to low until k values are collected.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: k equal to the number of distinct values; negative values (fine for a hash map, not for
 *           an array index); the output order is free, so sort before comparing.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int x : nums) freq[x]++;
        int n = nums.size();
        vector<vector<int>> bucket(n + 1);  // bucket[f] = values seen exactly f times
        for (auto& [value, f] : freq) bucket[f].push_back(value);
        vector<int> result;
        for (int f = n; f >= 1 && (int)result.size() < k; f--)
            for (int value : bucket[f]) {
                if ((int)result.size() == k) break;
                result.push_back(value);
            }
        return result;
    }
};

vector<int> sorted(vector<int> v) {
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    { vector<int> a{1, 1, 1, 2, 2, 3}; assert((sorted(s.topKFrequent(a, 2)) == vector<int>{1, 2})); }
    { vector<int> a{1}; assert((s.topKFrequent(a, 1) == vector<int>{1})); }                 // single
    { vector<int> a{4, -1, -1, 4, 7}; assert((sorted(s.topKFrequent(a, 3)) == vector<int>{-1, 4, 7})); }  // k = all
    { vector<int> a{5, 5, 5, -2, -2, 9}; assert((s.topKFrequent(a, 1) == vector<int>{5})); }
    cout << "0347-top-k-frequent-elements: OK\n";
}
