/*
 * Problem : Burst Balloons (LeetCode 312)
 * Link    : https://leetcode.com/problems/burst-balloons/
 * Pattern : Dynamic Programming (2D) / interval DP
 * Level   : Hard
 *
 * Task    : Popping a balloon scores the product of it and its current neighbours (missing neighbours count as 1).
 *           Pop all of them in the best order; return the maximum score.
 * Idea    : Think about the LAST balloon k popped inside an open interval (l, r): when it pops, its neighbours
 *           are exactly l and r, and the two sides were solved independently.
 *             best(l, r) = max over l < k < r of best(l, k) + a[l]*a[k]*a[r] + best(k, r)
 *           Pad the array with 1 at both ends. Choosing the FIRST balloon instead fails because the sides
 *           then depend on each other. n! orders by brute force.
 * Time    : O(n^3)      Space : O(n^2)
 * Pitfalls: Fill by increasing interval length so sub-intervals are ready. Open interval bounds (l, r).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        vector<int> a{1};
        a.insert(a.end(), nums.begin(), nums.end());
        a.push_back(1);
        int n = a.size();
        vector<vector<int>> best(n, vector<int>(n, 0));
        for (int len = 2; len < n; ++len)          // r - l
            for (int l = 0; l + len < n; ++l) {
                int r = l + len;
                for (int k = l + 1; k < r; ++k)
                    best[l][r] = max(best[l][r], best[l][k] + a[l] * a[k] * a[r] + best[k][r]);
            }
        return best[0][n - 1];
    }
};

int main() {
    Solution s;
    { vector<int> a{3, 1, 5, 8}; assert(s.maxCoins(a) == 167); }  // 15 + 120 + 24 + 8
    { vector<int> a{1, 5}; assert(s.maxCoins(a) == 10); }
    { vector<int> a{7}; assert(s.maxCoins(a) == 7); }             // edge: one balloon
    { vector<int> a{2, 3}; assert(s.maxCoins(a) == 9); }          // pop 2 (6), then 3 (3)
    cout << "0312-burst-balloons: OK\n";
}
