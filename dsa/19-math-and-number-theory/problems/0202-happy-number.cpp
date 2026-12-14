/*
 * Problem : Happy Number (LeetCode 202)
 * Link    : https://leetcode.com/problems/happy-number/
 * Pattern : Math + cycle detection (Floyd)
 * Level   : Easy
 *
 * Task    : Repeatedly replace a number by the sum of the squares of its digits; decide whether
 *           this process reaches 1.
 * Idea    : The sequence is deterministic and, once below 1000, stays below 1000 (a number with
 *           d digits maps to at most 81d), so it must eventually repeat: it either hits 1 (which
 *           maps to itself) or loops forever. Detect the loop with Floyd's tortoise and hare
 *           (O(1) memory) instead of a hash set: the fast pointer catches the slow one inside
 *           any cycle, and we only ask whether the meeting point is 1.
 * Time    : O(log n) per step, O(log n) steps      Space : O(1)
 * Pitfalls: n = 1 is happy; a hash set version is fine too - say why it terminates.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    static int step(int n) {
        int s = 0;
        while (n > 0) { int d = n % 10; s += d * d; n /= 10; }
        return s;
    }
public:
    bool isHappy(int n) {
        int slow = n, fast = step(n);
        while (fast != 1 && slow != fast) {
            slow = step(slow);
            fast = step(step(fast));
        }
        return fast == 1;
    }
};

int main() {
    Solution s;
    assert(s.isHappy(19));    // 19 -> 82 -> 68 -> 100 -> 1
    assert(!s.isHappy(2));
    assert(s.isHappy(1));     // edge: already 1
    assert(s.isHappy(7));     // 7 -> 49 -> 97 -> 130 -> 10 -> 1
    assert(!s.isHappy(4));    // 4 is on the unhappy cycle
    cout << "0202-happy-number: OK\n";
}
