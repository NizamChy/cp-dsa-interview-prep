/*
 * Problem : Coin Change II (LeetCode 518)
 * Link    : https://leetcode.com/problems/coin-change-ii/
 * Pattern : Dynamic Programming (2D) / unbounded knapsack counting
 * Level   : Medium
 *
 * Task    : Count the multisets of coins (unlimited supply) whose values add up to amount.
 * Idea    : ways[i][a] = ways using only the first i coin types. Either use no more of coin i (ways[i-1][a])
 *           or use one more (ways[i][a - c]). Collapsed to 1D: OUTER loop over coins, inner over amounts
 *           ascending (ascending = the same coin may be reused). This counts combinations, not orderings.
 * Time    : O(#coins * amount)      Space : O(amount)
 * Pitfalls: Swapping the loops (amount outer, coins inner) counts permutations instead (that is LC 377).
 *           ways[0] = 1 so amount 0 has one (empty) combination. The final answer fits in int, but
 *           intermediate cells may not, so accumulate in an unsigned 64-bit type.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        vector<unsigned long long> ways(amount + 1, 0);
        ways[0] = 1;
        for (int c : coins)                       // coins outer -> combinations
            for (int a = c; a <= amount; ++a)     // ascending -> unlimited copies of c
                ways[a] += ways[a - c];
        return (int)ways[amount];
    }
};

int main() {
    Solution s;
    { vector<int> c{1, 2, 5}; assert(s.change(5, c) == 4); }  // 5, 2+2+1, 2+1+1+1, 1*5
    { vector<int> c{2}; assert(s.change(3, c) == 0); }
    { vector<int> c{10}; assert(s.change(10, c) == 1); }
    { vector<int> c{7}; assert(s.change(0, c) == 1); }        // edge: amount 0 -> empty combination
    { vector<int> c{1, 2}; assert(s.change(4, c) == 3); }     // 1111, 112, 22 (LC 377 would say 5)
    cout << "0518-coin-change-ii: OK\n";
}
