/*
 * Problem : Task Scheduler (LeetCode 621)
 * Link    : https://leetcode.com/problems/task-scheduler/
 * Pattern : Heaps (greedy simulation) / counting formula
 * Level   : Medium
 *
 * Task    : Tasks are letters; identical tasks need at least n time units between them and the CPU
 *           may idle. Find the fewest time units needed to run them all.
 * Idea    : Greedy: at every time unit run the available task with the MOST copies left. That is
 *           right because the most frequent task is the one that forces idle time; running it
 *           as early as possible spreads its copies out. Simulate with a max-heap of remaining
 *           counts plus a FIFO queue of tasks cooling down (remaining count, time it is free).
 *           Closed form from the same reasoning: let f = highest frequency and m = how many tasks
 *           have it. The f copies of a top task create f-1 full "frames" of length n+1 plus a
 *           last frame holding the m top tasks: (f-1)*(n+1)+m. If there are more tasks than idle
 *           slots, no idling is needed and the answer is just the number of tasks.
 * Time    : formula O(N); heap simulation O(answer * log 26)      Space : O(26)
 * Pitfalls: Answer is at least tasks.size(). n = 0 means no cooldown.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> cnt{};
        for (char c : tasks) cnt[c - 'A']++;
        int f = *max_element(cnt.begin(), cnt.end());
        int m = (int)std::count(cnt.begin(), cnt.end(), f);
        return max((int)tasks.size(), (f - 1) * (n + 1) + m);
    }

    int leastIntervalHeap(vector<char>& tasks, int n) {
        array<int, 26> cnt{};
        for (char c : tasks) cnt[c - 'A']++;
        priority_queue<int> ready;
        for (int c : cnt)
            if (c) ready.push(c);
        queue<pair<int, int>> cooling;  // (remaining copies, time when it can run again)
        int t = 0;
        while (!ready.empty() || !cooling.empty()) {
            ++t;
            if (!ready.empty()) {
                int left = ready.top() - 1;
                ready.pop();
                if (left > 0) cooling.push({left, t + n});
            }
            if (!cooling.empty() && cooling.front().second == t) {
                ready.push(cooling.front().first);
                cooling.pop();
            }
        }
        return t;
    }
};

int main() {
    Solution s;
    auto check = [&](const string& str, int n, int want) {
        vector<char> v(str.begin(), str.end());
        assert(s.leastInterval(v, n) == want);
        assert(s.leastIntervalHeap(v, n) == want);
    };
    check("AAABBB", 2, 8);          // A B _ A B _ A B
    check("AAABBB", 0, 6);          // edge: no cooldown
    check("AAAAAABCDEFG", 2, 16);   // A dominates: 5 full frames + 1
    check("ACABDB", 1, 6);          // enough variety, no idling
    check("A", 5, 1);               // edge: single task
    cout << "0621-task-scheduler: OK\n";
}
