/*
 * Problem : Best Time to Buy and Sell Stock with Cooldown (LeetCode 309)
 * Link    : https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/
 * Pattern : Dynamic Programming (2D) / state machine
 * Level   : Medium
 *
 * Task    : Trade one share at a time, as many times as you like, but after selling you must sit out one day
 *           before buying again. Maximise profit.
 * Idea    : DP over (day, state) with 3 states: hold (own a share), sold (sold today, so tomorrow is cooldown),
 *           rest (no share, free to buy).
 *             hold' = max(hold, rest - p)     sold' = hold + p     rest' = max(rest, sold)
 *           The "2D" table is day x state; only the previous day is needed.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Buying must come from rest, NOT from sold (that is the cooldown). Start: hold = -inf
 *           (use INT_MIN / 2 to avoid overflow), sold = rest = 0. Answer is max(sold, rest).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int hold = INT_MIN / 2, sold = 0, rest = 0;
        for (int p : prices) {
            int h = max(hold, rest - p);
            int s = hold + p;
            int r = max(rest, sold);
            hold = h; sold = s; rest = r;
        }
        return max(sold, rest);
    }
};

int main() {
    Solution s;
    { vector<int> p{1, 2, 3, 0, 2}; assert(s.maxProfit(p) == 3); }        // buy, sell, cool, buy, sell
    { vector<int> p{1}; assert(s.maxProfit(p) == 0); }                    // edge: one day
    { vector<int> p{1, 2, 4}; assert(s.maxProfit(p) == 3); }
    { vector<int> p{6, 1, 6, 4, 3, 0, 2}; assert(s.maxProfit(p) == 7); }  // 1->6, cool, 0->2
    { vector<int> p{5, 4, 3, 2, 1}; assert(s.maxProfit(p) == 0); }        // falling market
    cout << "0309-best-time-to-buy-and-sell-stock-with-cooldown: OK\n";
}
