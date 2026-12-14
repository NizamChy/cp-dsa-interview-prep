/*
 * Problem : Number of Recent Calls (LeetCode 933)
 * Link    : https://leetcode.com/problems/number-of-recent-calls/
 * Pattern : Design (queue as a sliding time window)
 * Level   : Easy
 *
 * Task    : Each ping(t) arrives with a strictly increasing time t; return how many pings fall in
 *           the window [t - 3000, t].
 * Idea    : Because times only increase, a ping that is too old for the current window is too
 *           old for every later window too. So keep pings in a FIFO queue, pop from the front
 *           while front < t - 3000, push t, and the queue size is the answer. Each ping is pushed
 *           and popped once, so the cost is amortized O(1).
 * Time    : O(1) amortized per ping      Space : O(W) where W = pings inside one window
 * Pitfalls: The window is inclusive at both ends (t - 3000 counts).
 */
#include <bits/stdc++.h>
using namespace std;

class RecentCounter {
    queue<int> q;
public:
    RecentCounter() {}
    int ping(int t) {
        q.push(t);
        while (q.front() < t - 3000) q.pop();
        return q.size();
    }
};

int main() {
    {
        RecentCounter rc;
        assert(rc.ping(1) == 1);
        assert(rc.ping(100) == 2);
        assert(rc.ping(3001) == 3);   // window [1, 3001] still includes 1
        assert(rc.ping(3002) == 3);   // 1 drops out
    }
    {   // edge: far apart pings
        RecentCounter rc;
        assert(rc.ping(1) == 1);
        assert(rc.ping(10000) == 1);
        assert(rc.ping(13000) == 2);   // 10000 = 13000 - 3000 is still inside
        assert(rc.ping(13001) == 2);  // window [10001, 13001]: 10000 drops out
    }
    cout << "0933-number-of-recent-calls: OK\n";
}
