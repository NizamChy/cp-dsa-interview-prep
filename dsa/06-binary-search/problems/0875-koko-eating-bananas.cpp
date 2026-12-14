/*
 * Problem : Koko Eating Bananas (LeetCode 875)
 * Link    : https://leetcode.com/problems/koko-eating-bananas/
 * Pattern : Binary Search on the Answer
 * Level   : Medium
 *
 * Task    : Piles of bananas must all be eaten within h hours; each hour one pile loses up to k
 *           bananas. Find the smallest integer speed k that finishes in time.
 * Idea    : Trying every k from 1 upward is O(max * n). The key property is monotonicity: if speed k
 *           finishes in time, every faster speed also does. So the predicate "k is fast enough" looks
 *           like F F F T T T over k in [1, max pile], and we binary search for the first T. Checking a
 *           speed costs O(n): hours = sum of ceil(pile / k).
 * Time    : O(n log(max pile))      Space : O(1)
 * Pitfalls: ceil without floating point: (p + k - 1) / k; the hours total can exceed int (use long long);
 *           upper bound is max(piles), not sum; h == number of piles forces k = max pile.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        auto fastEnough = [&](int k) {
            long long hours = 0;
            for (int p : piles) hours += (p + (long long)k - 1) / k;
            return hours <= h;
        };
        int lo = 1, hi = *max_element(piles.begin(), piles.end());  // hi always works
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (fastEnough(mid)) hi = mid;  // mid works: answer is mid or smaller
            else lo = mid + 1;              // mid too slow: answer is larger
        }
        return lo;
    }
};

int main() {
    Solution s;
    { vector<int> p{3, 6, 7, 11}; assert(s.minEatingSpeed(p, 8) == 4); }
    { vector<int> p{30, 11, 23, 4, 20}; assert(s.minEatingSpeed(p, 5) == 30); }   // h == piles: max pile
    { vector<int> p{30, 11, 23, 4, 20}; assert(s.minEatingSpeed(p, 6) == 23); }
    { vector<int> p{1}; assert(s.minEatingSpeed(p, 1) == 1); }                      // edge
    { vector<int> p{1000000000}; assert(s.minEatingSpeed(p, 2) == 500000000); }      // large values
    { vector<int> p{5, 5}; assert(s.minEatingSpeed(p, 1000000000) == 1); }
    cout << "0875-koko-eating-bananas: OK\n";
}
