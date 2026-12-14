/*
 * Problem : Daily Temperatures (LeetCode 739)
 * Link    : https://leetcode.com/problems/daily-temperatures/
 * Pattern : Monotonic Stack (next greater element)
 * Level   : Medium
 *
 * Task    : For each day, report how many days you must wait for a strictly warmer day (0 if never).
 * Idea    : Scanning forward from each day is O(n^2) on a falling sequence. Keep a stack of days still
 *           waiting for a warmer day; their temperatures are non-increasing from bottom to top (a
 *           warmer day would already have answered them). When today is warmer than the top, today
 *           IS the answer for that day: pop it and record the distance, and repeat. Each day is pushed
 *           and popped once, so the total work is O(n).
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Strictly warmer (equal temperatures do not count, so pop on > not >=); days that never get
 *           an answer stay 0; store indices, not temperatures.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> answer(n, 0);
        vector<int> waiting;  // indices, temperatures non-increasing from bottom to top
        for (int i = 0; i < n; i++) {
            while (!waiting.empty() && temperatures[i] > temperatures[waiting.back()]) {
                answer[waiting.back()] = i - waiting.back();
                waiting.pop_back();
            }
            waiting.push_back(i);
        }
        return answer;
    }
};

int main() {
    Solution s;
    { vector<int> t{73, 74, 75, 71, 69, 72, 76, 73}; assert((s.dailyTemperatures(t) == vector<int>{1, 1, 4, 2, 1, 1, 0, 0})); }
    { vector<int> t{30, 40, 50, 60}; assert((s.dailyTemperatures(t) == vector<int>{1, 1, 1, 0})); }
    { vector<int> t{30, 60, 90}; assert((s.dailyTemperatures(t) == vector<int>{1, 1, 0})); }
    { vector<int> t{50}; assert((s.dailyTemperatures(t) == vector<int>{0})); }                    // edge
    { vector<int> t{70, 70, 71}; assert((s.dailyTemperatures(t) == vector<int>{2, 1, 0})); }      // equal is not warmer
    cout << "0739-daily-temperatures: OK\n";
}
