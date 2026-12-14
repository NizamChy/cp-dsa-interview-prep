/*
 * Problem : Gas Station (LeetCode 134)
 * Link    : https://leetcode.com/problems/gas-station/
 * Pattern : Greedy
 * Level   : Medium
 *
 * Task    : Stations on a loop give gas[i]; driving to the next costs cost[i]. Find the start from which a
 *           full lap is possible with an initially empty tank (unique if it exists), else -1.
 * Idea    : 1) If total gas < total cost, no start works. Otherwise one does.
 *           2) If starting at s the tank first goes negative when leaving j, then NO start in [s, j] works:
 *              each of them arrives at j with at most what s had (s entered them with tank >= 0), so they
 *              also fail at j. So jump the candidate to j + 1 and reset the tank. One pass.
 *           Brute force simulates from every start: O(n^2).
 * Time    : O(n)      Space : O(1)
 * Pitfalls: The total check is what makes the single pass correct - the last candidate is only valid
 *           because total >= 0 covers the wrap-around part we never re-simulated.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0, tank = 0, start = 0;
        for (int i = 0; i < (int)gas.size(); ++i) {
            int diff = gas[i] - cost[i];
            total += diff;
            tank += diff;
            if (tank < 0) {   // nothing in [start, i] can be a valid start
                start = i + 1;
                tank = 0;
            }
        }
        return total < 0 ? -1 : start;
    }
};

int main() {
    Solution s;
    { vector<int> g{1, 2, 3, 4, 5}, c{3, 4, 5, 1, 2}; assert(s.canCompleteCircuit(g, c) == 3); }
    { vector<int> g{2, 3, 4}, c{3, 4, 3}; assert(s.canCompleteCircuit(g, c) == -1); }
    { vector<int> g{5}, c{4}; assert(s.canCompleteCircuit(g, c) == 0); }              // edge: single station
    { vector<int> g{3, 1, 1}, c{1, 2, 2}; assert(s.canCompleteCircuit(g, c) == 0); }  // tank hits exactly 0
    { vector<int> g{5, 1, 2, 3, 4}, c{4, 4, 1, 5, 1}; assert(s.canCompleteCircuit(g, c) == 4); }
    cout << "0134-gas-station: OK\n";
}
