/*
 * Template : Fenwick tree / Binary Indexed Tree (point update, prefix/range sum, k-th search)
 *
 * Usage    : Fenwick<long long> f(n);   // indices 0..n-1, all zero
 *            f.add(i, delta);           // a[i] += delta
 *            f.prefix(r);               // a[0] + ... + a[r-1]   (r in [0, n])
 *            f.query(l, r);             // a[l] + ... + a[r-1]   (half-open)
 *            f.lowerBound(k);           // smallest i with prefix(i+1) >= k; n if none.
 *                                       // Requires all a[i] >= 0.
 * Variants : Range update + point query -> store differences: add(l, v), add(r, -v), value(i) = prefix(i+1).
 *            Inversion count -> iterate from left, answer += (#seen) - prefix(x+1), then add(x, 1).
 * When     : Prefix sums under point updates, counting smaller elements, order statistics on small values.
 * Complexity: O(log n) per operation, O(n) memory. Simpler and ~2x faster than a segment tree.
 */
#include <bits/stdc++.h>
using namespace std;

template <class T>
struct Fenwick {
    int n;
    vector<T> t;

    explicit Fenwick(int n_ = 0) : n(n_), t(n_ + 1, T()) {}

    void add(int i, T delta) {
        for (++i; i <= n; i += i & -i) t[i] += delta;
    }
    T prefix(int r) const {
        T s = T();
        for (; r > 0; r -= r & -r) s += t[r];
        return s;
    }
    T query(int l, int r) const { return prefix(r) - prefix(l); }

    int lowerBound(T k) const {
        int pos = 0, pw = 1;
        while (pw * 2 <= n) pw *= 2;
        for (; pw > 0; pw >>= 1) {
            if (pos + pw <= n && t[pos + pw] < k) {
                pos += pw;
                k -= t[pos];
            }
        }
        return pos;  // 0-indexed answer
    }
};

int main() {
    // Hand test
    {
        Fenwick<long long> f(5);  // a = [0,0,0,0,0]
        f.add(0, 3);
        f.add(2, 5);
        f.add(4, 1);  // a = [3,0,5,0,1]
        assert(f.prefix(0) == 0);
        assert(f.prefix(3) == 8);
        assert(f.query(1, 5) == 6);
        assert(f.lowerBound(1) == 0);
        assert(f.lowerBound(4) == 2);
        assert(f.lowerBound(9) == 4);
        assert(f.lowerBound(10) == 5);  // total is 9
    }
    // Random test against a plain array
    mt19937 rng(2024);
    for (int iter = 0; iter < 100; iter++) {
        int n = rng() % 40 + 1;
        Fenwick<long long> f(n);
        vector<long long> a(n, 0);
        for (int op = 0; op < 300; op++) {
            int i = rng() % n;
            long long v = rng() % 11;
            f.add(i, v);
            a[i] += v;
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            long long s = 0;
            for (int j = l; j < r; j++) s += a[j];
            assert(f.query(l, r) == s);
            long long k = rng() % 200;
            int expect = n;
            long long run = 0;
            for (int j = 0; j < n; j++) {
                run += a[j];
                if (run >= k) { expect = j; break; }
            }
            assert(f.lowerBound(k) == expect);
        }
    }
    // Inversion count demo
    {
        vector<int> a{3, 1, 2, 5, 4};  // inversions: (3,1) (3,2) (5,4) = 3
        Fenwick<int> f(6);
        long long inv = 0;
        for (int i = 0; i < (int)a.size(); i++) {
            inv += i - f.prefix(a[i] + 1);
            f.add(a[i], 1);
        }
        assert(inv == 3);
    }
    cout << "fenwick: OK\n";
    return 0;
}
