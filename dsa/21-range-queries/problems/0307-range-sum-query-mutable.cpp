/*
 * Problem : Range Sum Query - Mutable (LeetCode 307)
 * Link    : https://leetcode.com/problems/range-sum-query-mutable/
 * Pattern : Fenwick tree (BIT) / Segment tree
 * Level   : Medium
 *
 * Task    : Support two operations on an array: overwrite one element, and report the sum of an
 *           inclusive index range.
 * Idea    : Prefix sums make updates O(n); a plain array makes queries O(n). Both trees give
 *           O(log n) for both by storing sums of O(n) well-chosen blocks:
 *           * Fenwick: tree[i] covers (i - lowbit(i), i] where lowbit(i) = i & -i. A prefix query
 *             strips the low bit repeatedly (<= log n blocks); an update climbs by adding the low
 *             bit, touching exactly the blocks that contain the index.
 *           * Segment tree (iterative, size 2n): leaves at n..2n-1, node i = node 2i + node 2i+1.
 *             A query walks l and r up together, taking a node whenever it is a right/left child
 *             that is fully inside the range.
 *           Fenwick is shorter; a segment tree generalises to min/max/any associative operation.
 * Time    : O(n) build, O(log n) update and query      Space : O(n)
 * Pitfalls: Fenwick is 1-indexed; update is "set", so push the delta (val - old) and remember
 *           the current values.
 */
#include <bits/stdc++.h>
using namespace std;

class NumArrayFenwick {
    int n;
    vector<int> vals, tree;  // tree is 1-indexed
    void add(int i, int delta) { for (++i; i <= n; i += i & -i) tree[i] += delta; }
    int prefix(int i) const {  // sum of vals[0..i-1]
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
public:
    NumArrayFenwick(vector<int>& nums) : n(nums.size()), vals(nums), tree(n + 1, 0) {
        for (int i = 1; i <= n; ++i) {  // O(n) build: push each node into its parent
            tree[i] += nums[i - 1];
            int parent = i + (i & -i);
            if (parent <= n) tree[parent] += tree[i];
        }
    }
    void update(int index, int val) { add(index, val - vals[index]); vals[index] = val; }
    int sumRange(int left, int right) { return prefix(right + 1) - prefix(left); }
};

class NumArraySegTree {
    int n;
    vector<int> t;  // leaves at t[n..2n-1]
public:
    NumArraySegTree(vector<int>& nums) : n(nums.size()), t(2 * nums.size(), 0) {
        for (int i = 0; i < n; ++i) t[n + i] = nums[i];
        for (int i = n - 1; i > 0; --i) t[i] = t[2 * i] + t[2 * i + 1];
    }
    void update(int index, int val) {
        int i = index + n;
        for (t[i] = val; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1];
    }
    int sumRange(int left, int right) {  // inclusive
        int s = 0;
        for (int l = left + n, r = right + n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) s += t[l++];
            if (r & 1) s += t[--r];
        }
        return s;
    }
};

using NumArray = NumArrayFenwick;  // the class name LeetCode expects

template <class T>
void exampleTest() {
    vector<int> a{1, 3, 5};
    T na(a);
    assert(na.sumRange(0, 2) == 9);
    na.update(1, 2);
    assert(na.sumRange(0, 2) == 8);
    assert(na.sumRange(1, 1) == 2);   // edge: single element after update
}

template <class T>
void randomTest() {
    mt19937 rng(7);
    for (int iter = 0; iter < 50; ++iter) {
        int n = 1 + rng() % 20;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 201) - 100;
        vector<int> copyA = a;
        T na(copyA);
        for (int op = 0; op < 200; ++op) {
            if (rng() % 2) {
                int i = rng() % n, v = (int)(rng() % 201) - 100;
                a[i] = v;
                na.update(i, v);
            } else {
                int l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                int brute = 0;
                for (int k = l; k <= r; ++k) brute += a[k];
                assert(na.sumRange(l, r) == brute);
            }
        }
    }
}

int main() {
    exampleTest<NumArrayFenwick>();
    exampleTest<NumArraySegTree>();
    {   // edge: one element
        vector<int> a{-4};
        NumArray na(a);
        assert(na.sumRange(0, 0) == -4);
        na.update(0, 10);
        assert(na.sumRange(0, 0) == 10);
    }
    randomTest<NumArrayFenwick>();
    randomTest<NumArraySegTree>();
    cout << "0307-range-sum-query-mutable: OK\n";
}
