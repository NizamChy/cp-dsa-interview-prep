/*
 * Problem : Longest Increasing Subsequence (LeetCode 300)
 * Link    : https://leetcode.com/problems/longest-increasing-subsequence/
 * Pattern : Dynamic Programming (1D) / patience sorting
 * Level   : Medium
 *
 * Task    : Length of the longest strictly increasing subsequence (not necessarily contiguous).
 * Idea    : O(n^2) DP: len(i) = 1 + max len(j) over j < i with a[j] < a[i].
 *           O(n log n) patience: tails[k] = smallest possible tail of an increasing subsequence of length k+1.
 *           tails stays sorted; for each x, replace the first tail >= x (lower_bound) or append if none.
 *           Replacing keeps every length achievable while making its tail as small as possible.
 * Time    : O(n log n) (patience), O(n^2) (DP)      Space : O(n)
 * Pitfalls: tails is NOT an actual LIS, only its length is right. Strict increase -> lower_bound;
 *           non-decreasing variant -> upper_bound. To rebuild the sequence, store parent indices.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {  // O(n log n)
        vector<int> tails;
        for (int x : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), x);
            if (it == tails.end()) tails.push_back(x);
            else *it = x;
        }
        return tails.size();
    }

    int lengthOfLISQuadratic(vector<int>& nums) {  // O(n^2), the textbook DP
        int n = nums.size(), best = 0;
        vector<int> len(n, 1);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j)
                if (nums[j] < nums[i]) len[i] = max(len[i], len[j] + 1);
            best = max(best, len[i]);
        }
        return best;
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, int>> tests = {
        {{10, 9, 2, 5, 3, 7, 101, 18}, 4},  // 2,3,7,18
        {{0, 1, 0, 3, 2, 3}, 4},
        {{7, 7, 7, 7}, 1},                  // strictly increasing: duplicates don't extend
        {{5}, 1},                           // edge: single element
        {{4, 10, 4, 3, 8, 9}, 3},
    };
    for (auto& [a, want] : tests) {
        assert(s.lengthOfLIS(a) == want);
        assert(s.lengthOfLISQuadratic(a) == want);
    }
    cout << "0300-longest-increasing-subsequence: OK\n";
}
