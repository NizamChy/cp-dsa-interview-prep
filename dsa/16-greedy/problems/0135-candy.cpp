/*
 * Problem : Candy (LeetCode 135)
 * Link    : https://leetcode.com/problems/candy/
 * Pattern : Greedy / two passes
 * Level   : Hard
 *
 * Task    : Children in a line have ratings. Everyone gets at least one candy, and a child rated higher than
 *           a neighbour gets more than that neighbour. Minimise the total.
 * Idea    : Split the constraint in two. Left pass: if r[i] > r[i-1], c[i] = c[i-1] + 1, else 1 - this is the
 *           minimum satisfying all LEFT constraints. Right pass: if r[i] > r[i+1], c[i] = max(c[i], c[i+1]+1).
 *           Taking the max of two lower bounds satisfies both sides, and each value equals a lower bound
 *           that some constraint chain forces, so nothing can be smaller. O(1)-space slope counting exists.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Equal neighbours impose nothing (they can have any counts). Use max in the right pass, not assignment.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = ratings.size();
        vector<int> c(n, 1);
        for (int i = 1; i < n; ++i)
            if (ratings[i] > ratings[i - 1]) c[i] = c[i - 1] + 1;
        for (int i = n - 2; i >= 0; --i)
            if (ratings[i] > ratings[i + 1]) c[i] = max(c[i], c[i + 1] + 1);
        return accumulate(c.begin(), c.end(), 0);
    }
};

int main() {
    Solution s;
    { vector<int> r{1, 0, 2}; assert(s.candy(r) == 5); }               // 2 1 2
    { vector<int> r{1, 2, 2}; assert(s.candy(r) == 4); }               // 1 2 1
    { vector<int> r{1}; assert(s.candy(r) == 1); }                     // edge: one child
    { vector<int> r{1, 3, 4, 5, 2}; assert(s.candy(r) == 11); }        // 1 2 3 4 1
    { vector<int> r{1, 2, 87, 87, 87, 2, 1}; assert(s.candy(r) == 13); }  // 1 2 3 1 3 2 1
    cout << "0135-candy: OK\n";
}
