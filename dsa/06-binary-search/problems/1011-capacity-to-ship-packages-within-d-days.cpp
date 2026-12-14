/*
 * Problem : Capacity To Ship Packages Within D Days (LeetCode 1011)
 * Link    : https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/
 * Pattern : Binary Search on the Answer
 * Level   : Medium
 *
 * Task    : Packages must ship in the given order, one consecutive group per day, without exceeding
 *           the ship's capacity. Find the smallest capacity that ships everything within `days` days.
 * Idea    : For a fixed capacity, greedily packing each day as full as possible uses the fewest days
 *           (starting a new day earlier never helps). That check is O(n). And feasibility is monotonic:
 *           a larger ship never needs more days. So binary search the capacity between max(weight)
 *           (anything smaller can't carry the heaviest package) and sum(weights) (one day).
 * Time    : O(n log(sum))      Space : O(1)
 * Pitfalls: Lower bound must be the max weight, not 1 (otherwise the greedy check loops on a package
 *           that never fits); days == n gives max weight; days == 1 gives the sum.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        auto daysNeeded = [&](int cap) {
            int used = 1, load = 0;
            for (int w : weights) {
                if (load + w > cap) {  // start a new day
                    used++;
                    load = 0;
                }
                load += w;
            }
            return used;
        };
        int lo = *max_element(weights.begin(), weights.end());
        int hi = accumulate(weights.begin(), weights.end(), 0);  // fits in int: n * 500 <= 2.5e7
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (daysNeeded(mid) <= days) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};

int main() {
    Solution s;
    { vector<int> w{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; assert(s.shipWithinDays(w, 5) == 15); }
    { vector<int> w{3, 2, 2, 4, 1, 4}; assert(s.shipWithinDays(w, 3) == 6); }
    { vector<int> w{1, 2, 3, 1, 1}; assert(s.shipWithinDays(w, 4) == 3); }
    { vector<int> w{10}; assert(s.shipWithinDays(w, 1) == 10); }                       // edge: one package
    { vector<int> w{1, 2, 3}; assert(s.shipWithinDays(w, 1) == 6); }                   // one day: sum
    { vector<int> w{4, 1, 1}; assert(s.shipWithinDays(w, 3) == 4); }                   // a day per package
    cout << "1011-capacity-to-ship-packages-within-d-days: OK\n";
}
