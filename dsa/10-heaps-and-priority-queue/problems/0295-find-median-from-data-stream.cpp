/*
 * Problem : Find Median from Data Stream (LeetCode 295)
 * Link    : https://leetcode.com/problems/find-median-from-data-stream/
 * Pattern : Heaps (two heaps)
 * Level   : Hard
 *
 * Task    : Support adding numbers one at a time and asking for the median of everything so far.
 * Idea    : Split the numbers into a lower half (max-heap `lo`) and an upper half (min-heap `hi`)
 *           with every value in lo <= every value in hi, and sizes equal or lo one bigger. Then the
 *           median sits at the tops: lo.top() for odd count, the average of both tops for even.
 *           To add x: push it into lo, move lo's largest to hi (this keeps the ordering invariant
 *           no matter where x belongs), and if hi became bigger move hi's smallest back. Keeping
 *           the whole list sorted costs O(n) per insert; the heaps only touch O(log n).
 * Time    : addNum O(log n), findMedian O(1)      Space : O(n)
 * Pitfalls: Average as double (and avoid int overflow when adding the two tops). Keep the
 *           size invariant consistent with which top you read for odd counts.
 */
#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
    priority_queue<int> lo;                             // max-heap, lower half
    priority_queue<int, vector<int>, greater<int>> hi;  // min-heap, upper half

public:
    MedianFinder() {}

    void addNum(int num) {
        lo.push(num);
        hi.push(lo.top());
        lo.pop();
        if (hi.size() > lo.size()) {
            lo.push(hi.top());
            hi.pop();
        }
    }

    double findMedian() {
        if (lo.size() > hi.size()) return lo.top();
        return ((double)lo.top() + (double)hi.top()) / 2.0;
    }
};

int main() {
    {
        MedianFinder m;
        m.addNum(1);
        m.addNum(2);
        assert(m.findMedian() == 1.5);
        m.addNum(3);
        assert(m.findMedian() == 2.0);
    }
    {
        MedianFinder m;  // edge: one element
        m.addNum(5);
        assert(m.findMedian() == 5.0);
    }
    {
        MedianFinder m;  // decreasing negatives
        vector<double> want{-1, -1.5, -2, -2.5, -3};
        for (int i = 1; i <= 5; ++i) {
            m.addNum(-i);
            assert(m.findMedian() == want[i - 1]);
        }
    }
    {
        MedianFinder m;  // extremes: the sum of the two tops would overflow int
        m.addNum(INT_MAX);
        m.addNum(INT_MAX);
        assert(m.findMedian() == (double)INT_MAX);
        m.addNum(2);
        m.addNum(2);
        assert(m.findMedian() == ((double)INT_MAX + 2.0) / 2.0);
    }
    cout << "0295-find-median-from-data-stream: OK\n";
}
