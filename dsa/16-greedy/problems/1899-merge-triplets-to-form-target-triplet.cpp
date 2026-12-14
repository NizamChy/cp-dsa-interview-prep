/*
 * Problem : Merge Triplets to Form Target Triplet (LeetCode 1899)
 * Link    : https://leetcode.com/problems/merge-triplets-to-form-target-triplet/
 * Pattern : Greedy
 * Level   : Medium
 *
 * Task    : Merging two triplets takes the element-wise max. Using any of the given triplets (any number
 *           of merges), can you produce exactly the target triplet?
 * Idea    : Merging only increases coordinates, so any triplet with a coordinate ABOVE the target poisons
 *           the result and must never be used. Every other triplet is harmless (it can't exceed target), so
 *           merging ALL safe triplets is the best possible; check whether each target coordinate is
 *           hit exactly by some safe triplet.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Checking "some triplet matches coordinate k" without first excluding poisoned triplets is wrong.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool mergeTriplets(vector<vector<int>>& triplets, vector<int>& target) {
        bool hit[3] = {false, false, false};
        for (const auto& t : triplets) {
            if (t[0] > target[0] || t[1] > target[1] || t[2] > target[2]) continue;  // would overshoot
            for (int k = 0; k < 3; ++k)
                if (t[k] == target[k]) hit[k] = true;
        }
        return hit[0] && hit[1] && hit[2];
    }
};

int main() {
    Solution s;
    { vector<vector<int>> t{{2, 5, 3}, {1, 8, 4}, {1, 7, 5}}; vector<int> g{2, 7, 5}; assert(s.mergeTriplets(t, g)); }
    { vector<vector<int>> t{{3, 4, 5}, {4, 5, 6}}; vector<int> g{3, 2, 5}; assert(!s.mergeTriplets(t, g)); }
    { vector<vector<int>> t{{2, 5, 3}, {2, 3, 4}, {1, 2, 5}, {5, 2, 3}}; vector<int> g{5, 5, 5}; assert(s.mergeTriplets(t, g)); }
    { vector<vector<int>> t{{1, 1, 1}}; vector<int> g{1, 1, 1}; assert(s.mergeTriplets(t, g)); }  // edge: one exact triplet
    { vector<vector<int>> t{{1, 2, 9}, {1, 1, 1}}; vector<int> g{1, 2, 1}; assert(!s.mergeTriplets(t, g)); }  // only 2 comes with a poisoned 9
    cout << "1899-merge-triplets-to-form-target-triplet: OK\n";
}
