/*
 * Problem : Best Time to Buy and Sell Stock (LeetCode 121)
 * Link    : https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
 * Pattern : Sliding Window (running minimum)
 * Level   : Easy
 *
 * Task    : Given daily prices, choose one day to buy and a later day to sell for the largest
 *           profit; report 0 if no trade makes money.
 * Idea    : Brute force tries every (buy, sell) pair: O(n^2). For a fixed sell day, the best buy day
 *           is simply the cheapest day before it. So sweep once, remembering the minimum price so far
 *           (the left edge of the window jumps to any new low) and the best price - minimum.
 *           Why jumping is safe: a later sell day can only do better with the lower buy price.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Prices that only fall (answer 0, not negative); a single day; buying after selling is
 *           not allowed, so update the minimum AFTER computing today's profit (or equivalently, the
 *           same-day trade gives 0 which is harmless).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX, best = 0;
        for (int p : prices) {
            if (minPrice != INT_MAX) best = max(best, p - minPrice);
            minPrice = min(minPrice, p);
        }
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> p{7, 1, 5, 3, 6, 4}; assert(s.maxProfit(p) == 5); }
    { vector<int> p{7, 6, 4, 3, 1}; assert(s.maxProfit(p) == 0); }      // only falls
    { vector<int> p{5}; assert(s.maxProfit(p) == 0); }                  // edge: one day
    { vector<int> p{2, 4, 1}; assert(s.maxProfit(p) == 2); }            // the later low is too late
    { vector<int> p{3, 8, 1, 9}; assert(s.maxProfit(p) == 8); }         // the new low wins
    cout << "0121-best-time-to-buy-and-sell-stock: OK\n";
}
