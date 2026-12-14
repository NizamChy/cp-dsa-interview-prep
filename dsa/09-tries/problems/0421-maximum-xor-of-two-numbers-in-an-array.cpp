/*
 * Problem : Maximum XOR of Two Numbers in an Array (LeetCode 421)
 * Link    : https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/
 * Pattern : Binary trie (bitwise greedy)
 * Level   : Medium
 *
 * Task    : Pick two elements (possibly the same index) whose bitwise XOR is as large as possible.
 * Idea    : Checking all pairs is O(n^2). Instead store every number as a 31-bit string (most
 *           significant bit first) in a binary trie. For a query x, walk from the top bit and at
 *           each level prefer the child with the OPPOSITE bit of x, since that sets this bit of
 *           the XOR to 1. Greedy is correct because bit k is worth more than all lower bits
 *           together (2^k > 2^k - 1), so winning a higher bit always beats anything the lower
 *           bits could add. Insert all numbers, then query each one.
 * Time    : O(n * 31)      Space : O(n * 31) nodes
 * Pitfalls: Walk bits from high to low. Use a fixed width (31 bits for non-negative int) so all
 *           numbers align. One element: the answer is x ^ x = 0.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static const int BITS = 31;

public:
    int findMaximumXOR(vector<int>& nums) {
        vector<array<int, 2>> trie(1, {0, 0});  // node 0 is the root; 0 also means "no child"
        auto insertNum = [&](int x) {
            int cur = 0;
            for (int b = BITS - 1; b >= 0; --b) {
                int bit = (x >> b) & 1;
                if (!trie[cur][bit]) {
                    trie[cur][bit] = (int)trie.size();
                    trie.push_back({0, 0});
                }
                cur = trie[cur][bit];
            }
        };
        auto bestWith = [&](int x) {
            int cur = 0, res = 0;
            for (int b = BITS - 1; b >= 0; --b) {
                int want = ((x >> b) & 1) ^ 1;
                if (trie[cur][want]) {
                    res |= 1 << b;
                    cur = trie[cur][want];
                } else {
                    cur = trie[cur][want ^ 1];
                }
            }
            return res;
        };
        for (int x : nums) insertNum(x);
        int best = 0;
        for (int x : nums) best = max(best, bestWith(x));
        return best;
    }
};

int main() {
    Solution s;
    { vector<int> a{3, 10, 5, 25, 2, 8}; assert(s.findMaximumXOR(a) == 28); }  // 5 ^ 25
    { vector<int> a{14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70}; assert(s.findMaximumXOR(a) == 127); }
    { vector<int> a{0}; assert(s.findMaximumXOR(a) == 0); }                     // edge: one element
    { vector<int> a{1, 2}; assert(s.findMaximumXOR(a) == 3); }
    { vector<int> a{2147483647, 0}; assert(s.findMaximumXOR(a) == 2147483647); } // top bit used
    cout << "0421-maximum-xor-of-two-numbers-in-an-array: OK\n";
}
