/*
 * Problem : Kth Largest Element in a Stream (LeetCode 703)
 * Link    : https://leetcode.com/problems/kth-largest-element-in-a-stream/
 * Pattern : Heaps (size-k min-heap)
 * Level   : Easy
 *
 * Task    : Keep receiving numbers and, after each one, report the k-th largest value seen so far.
 * Idea    : Keep only the k largest values in a MIN-heap of size k. Its top is the smallest of the
 *           k largest, which is exactly the k-th largest overall. Why it is safe to throw values
 *           away: anything smaller than the current top already has k values above it, so it can
 *           never become the k-th largest later (values are only added, never removed). Sorting
 *           after every add would cost O(n log n) per call.
 * Time    : O(log k) per add, O(n log k) to build      Space : O(k)
 * Pitfalls: Use a min-heap, not a max-heap. The initial array may have fewer than k elements
 *           (the problem guarantees at least k after the first add).
 */
#include <bits/stdc++.h>
using namespace std;

class KthLargest {
    int k;
    priority_queue<int, vector<int>, greater<int>> pq;  // min-heap of the k largest

public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }

    int add(int val) {
        pq.push(val);
        if ((int)pq.size() > k) pq.pop();
        return pq.top();
    }
};

int main() {
    {
        vector<int> a{4, 5, 8, 2};
        KthLargest kl(3, a);
        assert(kl.add(3) == 4);
        assert(kl.add(5) == 5);
        assert(kl.add(10) == 5);
        assert(kl.add(9) == 8);
        assert(kl.add(4) == 8);
    }
    {
        vector<int> a;  // edge: starts empty, k = 1 means "running maximum"
        KthLargest kl(1, a);
        assert(kl.add(-3) == -3);
        assert(kl.add(-2) == -2);
        assert(kl.add(-4) == -2);
        assert(kl.add(0) == 0);
        assert(kl.add(4) == 4);
    }
    {
        vector<int> a{0};  // fewer than k at construction
        KthLargest kl(2, a);
        assert(kl.add(-1) == -1);
        assert(kl.add(1) == 0);
        assert(kl.add(-2) == 0);
        assert(kl.add(-4) == 0);
        assert(kl.add(3) == 1);
    }
    cout << "0703-kth-largest-element-in-a-stream: OK\n";
}
