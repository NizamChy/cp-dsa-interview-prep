/*
 * Problem : Range-query structures toolkit (not a LeetCode problem)
 * Link    : https://cp-algorithms.com/data_structures/segment_tree.html
 * Pattern : Range Queries
 * Level   : Reference
 *
 * Task    : Prefix sums (1D/2D), difference array, Fenwick tree, lazy segment tree (range add +
 *           range sum) and sparse table (range minimum), each compared against a brute force on
 *           random operations with a fixed seed.
 * Idea    : * Prefix sums: sum(l..r) = P[r+1] - P[l]; static data only.
 *           * Difference array: D[l] += v, D[r+1] -= v; one prefix pass applies all range adds.
 *           * Fenwick: tree[i] stores the sum of (i - lowbit(i), i]; O(log n) point add/prefix.
 *           * Lazy segment tree: a node fully covered by an update absorbs it as a pending "add"
 *             tag and fixes its own sum (len * v); tags are pushed to children only when a later
 *             operation must go deeper, so each operation still touches O(log n) nodes.
 *           * Sparse table: st[k][i] = min of the 2^k elements from i. Any range is the union of
 *             two overlapping power-of-two blocks, and overlap does not matter for min (idempotent),
 *             so queries are O(1) after O(n log n) build. No updates.
 * Time    : see README table      Space : O(n) (sparse table O(n log n))
 * Pitfalls: Off-by-one in inclusive ranges; overflow (sums in long long); forgetting push before
 *           recursing; sparse table cannot do sums in O(1) (sum is not idempotent).
 */
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Prefix1D {
    vector<ll> P;
    explicit Prefix1D(const vector<ll>& a) : P(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) P[i + 1] = P[i] + a[i];
    }
    ll query(int l, int r) const { return P[r + 1] - P[l]; }  // inclusive
};

struct Prefix2D {
    vector<vector<ll>> P;
    explicit Prefix2D(const vector<vector<ll>>& a) {
        int m = a.size(), n = m ? a[0].size() : 0;
        P.assign(m + 1, vector<ll>(n + 1, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) P[i + 1][j + 1] = a[i][j] + P[i][j + 1] + P[i + 1][j] - P[i][j];
    }
    ll query(int r1, int c1, int r2, int c2) const {  // inclusive corners
        return P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
    }
};

struct DiffArray {
    vector<ll> D;
    explicit DiffArray(int n) : D(n + 1, 0) {}
    void rangeAdd(int l, int r, ll v) { D[l] += v; D[r + 1] -= v; }
    vector<ll> build() const {
        vector<ll> out(D.size() - 1);
        ll run = 0;
        for (size_t i = 0; i + 1 < D.size(); ++i) { run += D[i]; out[i] = run; }
        return out;
    }
};

struct Fenwick {
    int n;
    vector<ll> tree;  // 1-indexed internally
    explicit Fenwick(int n_) : n(n_), tree(n_ + 1, 0) {}
    void add(int i, ll v) { for (++i; i <= n; i += i & -i) tree[i] += v; }
    ll prefix(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += tree[i]; return s; }  // [0, i)
    ll query(int l, int r) const { return prefix(r + 1) - prefix(l); }
    // smallest index i with prefix(i + 1) >= target (all values non-negative); n if none
    int lowerBound(ll target) const {
        int pos = 0, step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step > 0; step /= 2)
            if (pos + step <= n && tree[pos + step] < target) { pos += step; target -= tree[pos]; }
        return pos;  // 0-indexed answer
    }
};

struct LazySegTree {  // range add, range sum
    int n;
    vector<ll> sum, tag;
    explicit LazySegTree(const vector<ll>& a) : n(a.size()), sum(4 * max<size_t>(1, a.size()), 0),
                                                tag(4 * max<size_t>(1, a.size()), 0) {
        if (n) build(1, 0, n - 1, a);
    }
    void build(int x, int l, int r, const vector<ll>& a) {
        if (l == r) { sum[x] = a[l]; return; }
        int m = (l + r) / 2;
        build(2 * x, l, m, a);
        build(2 * x + 1, m + 1, r, a);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }
    void applyTag(int x, int l, int r, ll v) { sum[x] += v * (r - l + 1); tag[x] += v; }
    void pushDown(int x, int l, int r) {
        if (tag[x] == 0) return;
        int m = (l + r) / 2;
        applyTag(2 * x, l, m, tag[x]);
        applyTag(2 * x + 1, m + 1, r, tag[x]);
        tag[x] = 0;
    }
    void update(int x, int l, int r, int ql, int qr, ll v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { applyTag(x, l, r, v); return; }
        pushDown(x, l, r);
        int m = (l + r) / 2;
        update(2 * x, l, m, ql, qr, v);
        update(2 * x + 1, m + 1, r, ql, qr, v);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }
    ll query(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[x];
        pushDown(x, l, r);
        int m = (l + r) / 2;
        return query(2 * x, l, m, ql, qr) + query(2 * x + 1, m + 1, r, ql, qr);
    }
    void rangeAdd(int l, int r, ll v) { update(1, 0, n - 1, l, r, v); }
    ll rangeSum(int l, int r) { return query(1, 0, n - 1, l, r); }
};

struct SparseTableMin {
    vector<int> lg;
    vector<vector<ll>> st;
    explicit SparseTableMin(const vector<ll>& a) {
        int n = a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;
        int levels = lg[max(n, 1)] + 1;
        st.assign(levels, vector<ll>(n));
        if (n) st[0] = a;
        for (int k = 1; k < levels; ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }
    ll query(int l, int r) const {  // inclusive, O(1)
        int k = lg[r - l + 1];
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

int main() {
    mt19937 rng(42);
    auto rnd = [&](int lo, int hi) { return lo + (int)(rng() % (unsigned)(hi - lo + 1)); };

    // fixed examples
    {
        Prefix1D p({3, -1, 4, 1, 5});
        assert(p.query(0, 4) == 12 && p.query(1, 3) == 4 && p.query(2, 2) == 4);
        DiffArray d(5);
        d.rangeAdd(1, 3, 2);
        d.rangeAdd(0, 0, 5);
        d.rangeAdd(3, 4, -1);
        assert((d.build() == vector<ll>{5, 2, 2, 1, -1}));
        SparseTableMin sp({5, 2, 8, 1, 9, 3});
        assert(sp.query(0, 2) == 2 && sp.query(2, 5) == 1 && sp.query(4, 4) == 9);
        LazySegTree seg({1, 2, 3, 4, 5});
        seg.rangeAdd(1, 3, 10);
        assert(seg.rangeSum(0, 4) == 45 && seg.rangeSum(2, 2) == 13 && seg.rangeSum(4, 4) == 5);
        Fenwick fw(5);
        for (int i = 0; i < 5; ++i) fw.add(i, i + 1);  // 1 2 3 4 5
        assert(fw.query(0, 4) == 15 && fw.query(1, 2) == 5);
        assert(fw.lowerBound(1) == 0 && fw.lowerBound(4) == 2 && fw.lowerBound(15) == 4 && fw.lowerBound(16) == 5);
    }

    for (int iter = 0; iter < 100; ++iter) {
        int n = rnd(1, 30);
        vector<ll> a(n);
        for (ll& x : a) x = rnd(-50, 50);

        // Prefix1D
        Prefix1D p1(a);
        for (int q = 0; q < 50; ++q) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            assert(p1.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
        }

        // Prefix2D
        int m = rnd(1, 8), w = rnd(1, 8);
        vector<vector<ll>> g(m, vector<ll>(w));
        for (auto& row : g) for (ll& x : row) x = rnd(-9, 9);
        Prefix2D p2(g);
        for (int q = 0; q < 30; ++q) {
            int r1 = rnd(0, m - 1), r2 = rnd(r1, m - 1), c1 = rnd(0, w - 1), c2 = rnd(c1, w - 1);
            ll brute = 0;
            for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) brute += g[i][j];
            assert(p2.query(r1, c1, r2, c2) == brute);
        }

        // DiffArray
        DiffArray d(n);
        vector<ll> naive(n, 0);
        for (int q = 0; q < 30; ++q) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1), v = rnd(-5, 5);
            d.rangeAdd(l, r, v);
            for (int i = l; i <= r; ++i) naive[i] += v;
        }
        assert((d.build() == naive));

        // Fenwick (point add + range sum) and LazySegTree (range add + range sum)
        Fenwick fw(n);
        for (int i = 0; i < n; ++i) fw.add(i, a[i]);
        vector<ll> cur = a;
        LazySegTree seg(a);
        vector<ll> segArr = a;
        for (int q = 0; q < 100; ++q) {
            int op = rnd(0, 3);
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (op == 0) {
                int v = rnd(-20, 20);
                fw.add(l, v);
                cur[l] += v;
            } else if (op == 1) {
                assert(fw.query(l, r) == accumulate(cur.begin() + l, cur.begin() + r + 1, 0LL));
            } else if (op == 2) {
                int v = rnd(-20, 20);
                seg.rangeAdd(l, r, v);
                for (int i = l; i <= r; ++i) segArr[i] += v;
            } else {
                assert(seg.rangeSum(l, r) == accumulate(segArr.begin() + l, segArr.begin() + r + 1, 0LL));
            }
        }

        // SparseTableMin
        SparseTableMin sp(a);
        for (int q = 0; q < 50; ++q) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            assert(sp.query(l, r) == *min_element(a.begin() + l, a.begin() + r + 1));
        }
    }
    cout << "range-structures: OK\n";
}
