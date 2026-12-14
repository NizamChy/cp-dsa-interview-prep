/*
 * Template : Sparse table for static range queries with an idempotent operation (min, max, gcd, and, or)
 *
 * Usage    : SparseTable<int> st(a, [](int x, int y) { return min(x, y); });
 *            st.query(l, r);   // op over a[l..r], inclusive, 0-indexed, requires l <= r
 * When     : The array never changes and there are many range-min/max/gcd queries (e.g. 1e6 queries).
 *            Also used for LCA via Euler tour + RMQ.
 * Complexity: O(n log n) build and memory, O(1) per query.
 * Pitfalls : Only for idempotent ops (op(x, x) == x). Range SUM is NOT idempotent: the two overlapping
 *            blocks would double count; use prefix sums or a Fenwick tree instead.
 */
#include <bits/stdc++.h>
using namespace std;

template <class T>
struct SparseTable {
    vector<vector<T>> st;
    vector<int> lg;
    function<T(const T&, const T&)> op;

    SparseTable(const vector<T>& a, function<T(const T&, const T&)> f) : op(f) {
        int n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        int levels = lg[n] + 1;
        st.assign(levels, a);
        for (int k = 1; k < levels; k++)
            for (int i = 0; i + (1 << k) <= n; i++) st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }

    T query(int l, int r) const {
        int k = lg[r - l + 1];
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

int main() {
    // Hand test
    {
        vector<int> a{4, 6, 1, 5, 7, 3};
        SparseTable<int> mnT(a, [](const int& x, const int& y) { return min(x, y); });
        SparseTable<int> mxT(a, [](const int& x, const int& y) { return max(x, y); });
        assert(mnT.query(0, 5) == 1);
        assert(mnT.query(3, 5) == 3);
        assert(mnT.query(4, 4) == 7);
        assert(mxT.query(0, 2) == 6);
        assert(mxT.query(2, 5) == 7);
        vector<int> g{12, 18, 24, 9};
        SparseTable<int> gT(g, [](const int& x, const int& y) { return std::gcd(x, y); });
        assert(gT.query(0, 2) == 6);
        assert(gT.query(0, 3) == 3);
    }
    // Random test against brute force
    mt19937 rng(99);
    for (int iter = 0; iter < 200; iter++) {
        int n = rng() % 50 + 1;
        vector<int> a(n);
        for (auto& x : a) x = (int)(rng() % 1000) - 500;
        SparseTable<int> mnT(a, [](const int& x, const int& y) { return min(x, y); });
        for (int l = 0; l < n; l++) {
            int m = INT_MAX;
            for (int r = l; r < n; r++) {
                m = min(m, a[r]);
                assert(mnT.query(l, r) == m);
            }
        }
    }
    cout << "sparse-table: OK\n";
    return 0;
}
