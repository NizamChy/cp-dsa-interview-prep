/*
 * Problem : Car Fleet (LeetCode 853)
 * Link    : https://leetcode.com/problems/car-fleet/
 * Pattern : Monotonic Stack (sorted by position)
 * Level   : Medium
 *
 * Task    : Cars on a one-lane road drive toward a target; a faster car that catches a slower one ahead
 *           must slow down and they travel together as one fleet. Count the fleets that reach the target.
 * Idea    : Simulating time is messy. Sort cars by position, closest to the target first, and compute
 *           each car's arrival time if it were alone. A car behind can never pass the car ahead, so if
 *           its solo time is <= the arrival time of the fleet in front of it, it catches up (at or
 *           before the target) and merges into that fleet. Otherwise it arrives strictly later and
 *           starts a new fleet, which becomes the new "fleet in front". The fleet times kept form a
 *           strictly increasing stack; its size is the answer.
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: Sort by position descending (the car nearest the target decides); a car that catches up
 *           exactly at the target still merges (<=); compare times without integer division (use
 *           doubles or cross-multiplication).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<pair<int, int>> cars(n);
        for (int i = 0; i < n; i++) cars[i] = {position[i], speed[i]};
        sort(cars.begin(), cars.end(), greater<pair<int, int>>());  // nearest to target first
        vector<double> fleets;  // arrival time of each fleet, increasing
        for (auto& [pos, spd] : cars) {
            double t = (double)(target - pos) / spd;
            if (fleets.empty() || t > fleets.back()) fleets.push_back(t);  // cannot catch up: new fleet
        }
        return fleets.size();
    }
};

int main() {
    Solution s;
    { vector<int> p{10, 8, 0, 5, 3}, v{2, 4, 1, 1, 3}; assert(s.carFleet(12, p, v) == 3); }
    { vector<int> p{3}, v{3}; assert(s.carFleet(10, p, v) == 1); }                       // edge: one car
    { vector<int> p{0, 2, 4}, v{4, 2, 1}; assert(s.carFleet(100, p, v) == 1); }          // all merge
    { vector<int> p{6, 8}, v{3, 2}; assert(s.carFleet(10, p, v) == 2); }                 // 4/3 > 1: never catches
    { vector<int> p{0, 5}, v{2, 1}; assert(s.carFleet(10, p, v) == 1); }                 // meet exactly at target
    cout << "0853-car-fleet: OK\n";
}
