/*
 * Problem : Hand of Straights (LeetCode 846)
 * Link    : https://leetcode.com/problems/hand-of-straights/
 * Pattern : Greedy / ordered map
 * Level   : Medium
 *
 * Task    : Can the cards be split into groups of exactly groupSize consecutive values?
 * Idea    : The smallest remaining card x cannot be the middle or end of a run (nothing smaller is left),
 *           so it MUST start a run x, x+1, ..., x+groupSize-1. Forced choice = greedy is safe.
 *           Process values in increasing order from an ordered count map; when value x still has c copies,
 *           start c runs at x at once by subtracting c from each of the next groupSize values.
 * Time    : O(n log n)      Space : O(n)
 * Pitfalls: n % groupSize != 0 -> false immediately. Subtracting a missing/insufficient value -> false.
 *           Same problem as LC 1296 (Divide Array in Sets of K Consecutive Numbers).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (hand.size() % groupSize != 0) return false;
        map<int, int> cnt;
        for (int x : hand) ++cnt[x];
        for (auto& [x, c] : cnt) {
            if (c == 0) continue;
            int runs = c;  // every remaining copy of x starts its own run
            for (int v = x; v < x + groupSize; ++v) {
                auto it = cnt.find(v);
                if (it == cnt.end() || it->second < runs) return false;
                it->second -= runs;
            }
        }
        return true;
    }
};

int main() {
    Solution s;
    { vector<int> h{1, 2, 3, 6, 2, 3, 4, 7, 8}; assert(s.isNStraightHand(h, 3)); }  // 123 234 678
    { vector<int> h{1, 2, 3, 4, 5}; assert(!s.isNStraightHand(h, 4)); }             // 5 % 4 != 0
    { vector<int> h{1}; assert(s.isNStraightHand(h, 1)); }                          // edge: size-1 groups
    { vector<int> h{1, 1, 2, 2, 3, 3}; assert(s.isNStraightHand(h, 3)); }
    { vector<int> h{1, 2, 4, 5}; assert(s.isNStraightHand(h, 2)); }                 // 12 45 is fine
    { vector<int> h{1, 3, 4, 5}; assert(!s.isNStraightHand(h, 2)); }                // 1 has no partner
    cout << "0846-hand-of-straights: OK\n";
}
