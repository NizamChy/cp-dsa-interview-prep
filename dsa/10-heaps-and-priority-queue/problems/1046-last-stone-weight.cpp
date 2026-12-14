/*
 * Problem : Last Stone Weight (LeetCode 1046)
 * Link    : https://leetcode.com/problems/last-stone-weight/
 * Pattern : Heaps (max-heap simulation)
 * Level   : Easy
 *
 * Task    : Repeatedly smash the two heaviest stones (equal ones vanish, otherwise the difference
 *           survives) and report what is left, or 0 if nothing is.
 * Idea    : The process always needs the current two largest values, and it inserts a new value
 *           after each smash. A max-heap gives "largest" in O(1) and supports insert/remove in
 *           O(log n), so each round is O(log n). Re-sorting the array every round would be
 *           O(n log n) per round, O(n^2 log n) total.
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: Push the difference only if it is non-zero. Return 0 for an empty heap.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());  // heapify in O(n)
        while (pq.size() > 1) {
            int y = pq.top(); pq.pop();
            int x = pq.top(); pq.pop();
            if (y != x) pq.push(y - x);
        }
        return pq.empty() ? 0 : pq.top();
    }
};

int main() {
    Solution s;
    { vector<int> a{2, 7, 4, 1, 8, 1}; assert(s.lastStoneWeight(a) == 1); }
    { vector<int> a{1}; assert(s.lastStoneWeight(a) == 1); }       // edge: single stone
    { vector<int> a{2, 2}; assert(s.lastStoneWeight(a) == 0); }    // everything destroyed
    { vector<int> a{3, 7, 2}; assert(s.lastStoneWeight(a) == 2); } // 7-3=4, 4-2=2
    cout << "1046-last-stone-weight: OK\n";
}
