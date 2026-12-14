/*
 * Problem : Kth Largest Element in an Array (LeetCode 215)
 * Link    : https://leetcode.com/problems/kth-largest-element-in-an-array/
 * Pattern : Heaps / Quickselect
 * Level   : Medium
 *
 * Task    : Return the value that would sit at position k (1-indexed) if the array were sorted
 *           in descending order, without fully sorting it.
 * Idea    : (1) Heap: keep a min-heap of the k largest values; its top is the answer (same
 *           argument as LC 703). O(n log k), great when k is small or data streams in.
 *           (2) Quickselect: the k-th largest is the element at index n-k of the ascending order.
 *           Partition around a random pivot into < pivot | == pivot | > pivot. After partitioning
 *           the "==" block is already in its final sorted position, so if n-k falls inside it we
 *           are done; otherwise only ONE side can contain index n-k and we recurse into it alone.
 *           Expected work n + n/2 + n/4 + ... = O(n). Random pivots make the O(n^2) worst case
 *           vanishingly unlikely; three-way partitioning keeps many duplicates from degrading it.
 * Time    : heap O(n log k); quickselect O(n) expected, O(n^2) worst      Space : O(k) / O(1)
 * Pitfalls: Off-by-one between "k-th largest" and index n-k. Duplicates (all-equal arrays) break
 *           naive two-way Lomuto partitions. Quickselect reorders the input.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Quickselect with random pivot and three-way (Dutch national flag) partition.
    int findKthLargest(vector<int>& nums, int k) {
        static mt19937 rng(20240601);
        int target = (int)nums.size() - k;  // index in ascending order
        int lo = 0, hi = (int)nums.size() - 1;
        while (true) {
            int pivot = nums[lo + (int)(rng() % (unsigned)(hi - lo + 1))];
            int lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) swap(nums[lt++], nums[i++]);
                else if (nums[i] > pivot) swap(nums[i], nums[gt--]);
                else ++i;
            }
            // nums[lo..lt-1] < pivot, nums[lt..gt] == pivot, nums[gt+1..hi] > pivot
            if (target < lt) hi = lt - 1;
            else if (target > gt) lo = gt + 1;
            else return pivot;
        }
    }

    // Min-heap holding the k largest values seen so far.
    int findKthLargestHeap(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int x : nums) {
            pq.push(x);
            if ((int)pq.size() > k) pq.pop();
        }
        return pq.top();
    }
};

int main() {
    Solution s;
    struct Case { vector<int> v; int k, want; };
    vector<Case> tests = {
        {{3, 2, 1, 5, 6, 4}, 2, 5},
        {{3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4},
        {{1}, 1, 1},                    // edge: single element
        {{2, 2, 2, 2}, 3, 2},           // all duplicates
        {{-1, -5, 0, 7}, 4, -5},        // k = n: the minimum
        {{9, 8, 7, 6, 5, 4, 3, 2, 1}, 1, 9},
    };
    for (auto& [v, k, want] : tests) {
        vector<int> a = v, b = v;
        assert(s.findKthLargest(a, k) == want);
        assert(s.findKthLargestHeap(b, k) == want);
    }
    cout << "0215-kth-largest-element-in-an-array: OK\n";
}
