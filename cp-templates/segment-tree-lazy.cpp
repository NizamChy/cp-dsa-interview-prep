/*
 * Template : Segment tree with lazy propagation (range add, range sum, range min)
 *
 * Usage    : LazySegTree st(vector<long long> a);   // a must be non-empty
 *            st.add(l, r, v);       // a[l..r] += v        (inclusive bounds, 0-indexed)
 *            st.sum(l, r);          // a[l] + ... + a[r]
 *            st.minimum(l, r);      // min(a[l..r])
 * Adapting : To support another operation, change the three places marked (*):
 *            what a node stores, how a pending tag is applied to a node, and how two children combine.
 *            "Range assign" needs a separate tag with priority over "add".
 * When     : Range updates AND range queries together (Fenwick handles only simple cases).
 * Complexity: O(n) build, O(log n) per update/query, O(4n) memory.
 * Pitfalls : sum may overflow int -> use long long; disjoint query must return the identity (0 / +INF).
 */
#include <bits/stdc++.h>
using namespace std;

struct LazySegTree {
    int n;
    vector<long long> sm, mn, lz;  // (*) node data + pending add tag

    explicit LazySegTree(const vector<long long>& a) : n((int)a.size()), sm(4 * n), mn(4 * n), lz(4 * n, 0) {
        build(1, 0, n - 1, a);
    }

    void pull(int x) {  // (*) combine children
        sm[x] = sm[2 * x] + sm[2 * x + 1];
        mn[x] = min(mn[2 * x], mn[2 * x + 1]);
    }
    void applyNode(int x, int l, int r, long long v) {  // (*) apply a tag to a whole node
        sm[x] += v * (r - l + 1);
        mn[x] += v;
        lz[x] += v;
    }
    void push(int x, int l, int r) {
        if (lz[x] != 0) {
            int m = (l + r) / 2;
            applyNode(2 * x, l, m, lz[x]);
            applyNode(2 * x + 1, m + 1, r, lz[x]);
            lz[x] = 0;
        }
    }
    void build(int x, int l, int r, const vector<long long>& a) {
        if (l == r) {
            sm[x] = mn[x] = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(2 * x, l, m, a);
        build(2 * x + 1, m + 1, r, a);
        pull(x);
    }
    void update(int x, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            applyNode(x, l, r, v);
            return;
        }
        push(x, l, r);
        int m = (l + r) / 2;
        update(2 * x, l, m, ql, qr, v);
        update(2 * x + 1, m + 1, r, ql, qr, v);
        pull(x);
    }
    long long querySum(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sm[x];
        push(x, l, r);
        int m = (l + r) / 2;
        return querySum(2 * x, l, m, ql, qr) + querySum(2 * x + 1, m + 1, r, ql, qr);
    }
    long long queryMin(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return LLONG_MAX;
        if (ql <= l && r <= qr) return mn[x];
        push(x, l, r);
        int m = (l + r) / 2;
        return min(queryMin(2 * x, l, m, ql, qr), queryMin(2 * x + 1, m + 1, r, ql, qr));
    }

    void add(int l, int r, long long v) { update(1, 0, n - 1, l, r, v); }
    long long sum(int l, int r) { return querySum(1, 0, n - 1, l, r); }
    long long minimum(int l, int r) { return queryMin(1, 0, n - 1, l, r); }
};

int main() {
    // Hand test
    {
        LazySegTree st({5, 3, 8, 6, 1});
        assert(st.sum(0, 4) == 23);
        assert(st.minimum(0, 3) == 3);
        st.add(1, 3, 10);  // [5, 13, 18, 16, 1]
        assert(st.sum(1, 2) == 31);
        assert(st.minimum(0, 3) == 5);
        assert(st.minimum(4, 4) == 1);
        st.add(0, 4, -2);  // [3, 11, 16, 14, -1]
        assert(st.sum(0, 4) == 43);
        assert(st.minimum(1, 3) == 11);
    }
    // Random test against a plain array
    mt19937 rng(777);
    for (int iter = 0; iter < 100; iter++) {
        int n = rng() % 40 + 1;
        vector<long long> a(n);
        for (auto& x : a) x = (long long)(rng() % 201) - 100;
        LazySegTree st(a);
        for (int op = 0; op < 300; op++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            if (rng() % 2) {
                long long v = (long long)(rng() % 201) - 100;
                st.add(l, r, v);
                for (int i = l; i <= r; i++) a[i] += v;
            } else {
                long long s = 0, m = LLONG_MAX;
                for (int i = l; i <= r; i++) s += a[i], m = min(m, a[i]);
                assert(st.sum(l, r) == s);
                assert(st.minimum(l, r) == m);
            }
        }
    }
    cout << "segment-tree-lazy: OK\n";
    return 0;
}
