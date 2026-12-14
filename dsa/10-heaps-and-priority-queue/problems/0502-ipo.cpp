/*
 * Problem : IPO (LeetCode 502)
 * Link    : https://leetcode.com/problems/ipo/
 * Pattern : Heaps (two-pointer over sorted list + max-heap)
 * Level   : Hard
 *
 * Task    : Starting with capital w, finish at most k projects one by one; each needs a minimum
 *           capital to start and adds its profit to your capital. Maximise the final capital.
 * Idea    : Greedy: each round, among the projects you can currently afford, do the most
 *           profitable one. Why that is optimal: profits are non-negative, so capital never
 *           shrinks and the set of affordable projects only grows; taking the biggest profit now
 *           gives the largest capital, which unlocks a superset of what any other choice would
 *           unlock. Implementation: sort projects by required capital, and each round move every
 *           newly affordable project into a max-heap of profits (pointer only moves forward),
 *           then pop the best. Stop early if the heap is empty.
 * Time    : O(n log n + k log n)      Space : O(n)
 * Pitfalls: Stop when nothing is affordable (do not pop an empty heap). k may exceed n.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = (int)profits.size();
        vector<pair<int, int>> proj(n);  // (capital needed, profit)
        for (int i = 0; i < n; ++i) proj[i] = {capital[i], profits[i]};
        sort(proj.begin(), proj.end());
        priority_queue<int> best;
        int i = 0;
        while (k-- > 0) {
            while (i < n && proj[i].first <= w) best.push(proj[i++].second);
            if (best.empty()) break;  // nothing affordable, capital cannot grow
            w += best.top();
            best.pop();
        }
        return w;
    }
};

int main() {
    Solution s;
    { vector<int> p{1, 2, 3}, c{0, 1, 1}; assert(s.findMaximizedCapital(2, 0, p, c) == 4); }
    { vector<int> p{1, 2, 3}, c{0, 1, 2}; assert(s.findMaximizedCapital(3, 0, p, c) == 6); }
    { vector<int> p{1}, c{1}; assert(s.findMaximizedCapital(1, 0, p, c) == 0); }         // edge: unaffordable
    { vector<int> p{1, 2, 3}, c{0, 1, 1}; assert(s.findMaximizedCapital(10, 0, p, c) == 6); } // k > n
    { vector<int> p{5, 1}, c{0, 0}; assert(s.findMaximizedCapital(1, 3, p, c) == 8); }   // pick the max
    cout << "0502-ipo: OK\n";
}
