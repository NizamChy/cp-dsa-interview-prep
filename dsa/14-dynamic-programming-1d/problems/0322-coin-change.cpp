/*
 * Problem : Coin Change (LeetCode 322)
 * Link    : https://leetcode.com/problems/coin-change/
 * Pattern : Dynamic Programming (1D) / unbounded knapsack
 * Level   : Medium
 *
 * Task    : Given coin denominations (unlimited supply), find the fewest coins summing to amount, or -1.
 * Idea    : best(a) = 1 + min over coins c <= a of best(a - c), best(0) = 0. Greedy "largest coin first"
 *           is wrong for arbitrary coin systems (coins {1,3,4}, amount 6: greedy 4+1+1 = 3, optimal 3+3 = 2).
 *           Equivalent view: BFS on amounts where each coin is an edge of weight 1.
 * Time    : O(amount * #coins)      Space : O(amount)
 * Pitfalls: Use amount+1 as "infinity" (never INT_MAX, or best+1 overflows). amount = 0 -> 0, not -1.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;  // more coins than any real answer can use
        vector<int> best(amount + 1, INF);
        best[0] = 0;
        for (int a = 1; a <= amount; ++a)
            for (int c : coins)
                if (c <= a) best[a] = min(best[a], best[a - c] + 1);
        return best[amount] == INF ? -1 : best[amount];
    }
};

int main() {
    Solution s;
    { vector<int> c{1, 2, 5}; assert(s.coinChange(c, 11) == 3); }  // 5+5+1
    { vector<int> c{2}; assert(s.coinChange(c, 3) == -1); }         // impossible
    { vector<int> c{1}; assert(s.coinChange(c, 0) == 0); }          // edge: amount 0
    { vector<int> c{1, 3, 4}; assert(s.coinChange(c, 6) == 2); }    // greedy would say 3
    { vector<int> c{186, 419, 83, 408}; assert(s.coinChange(c, 6249) == 20); }
    cout << "0322-coin-change: OK\n";
}
