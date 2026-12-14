/*
 * Template : Disjoint Set Union (Union-Find) with path compression + union by size
 *
 * Usage    : DSU d(n);            // vertices 0..n-1, each in its own set
 *            d.unite(a, b);       // returns true if a and b were in different sets
 *            d.same(a, b);        // are a and b connected?
 *            d.compSize(a);       // size of a's set
 *            d.components;        // current number of sets
 * When     : Kruskal MST, connectivity queries with only additions, cycle detection in undirected graphs,
 *            grouping equal items (accounts merge, islands with additions), offline "is connected" queries.
 * Complexity: O(alpha(n)) amortized per operation (practically constant), O(n) memory.
 * Pitfalls : DSU cannot delete edges (use offline tricks / rollback DSU for that).
 */
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    int components;

    explicit DSU(int n) : parent(n), sz(n, 1), components(n) { iota(parent.begin(), parent.end(), 0); }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];  // path halving
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int compSize(int a) { return sz[find(a)]; }
};

int main() {
    // Hand test
    {
        DSU d(5);
        assert(d.components == 5);
        assert(d.unite(0, 1));
        assert(d.unite(3, 4));
        assert(!d.unite(1, 0));
        assert(d.same(0, 1) && !d.same(1, 3));
        assert(d.compSize(4) == 2);
        assert(d.components == 3);
        assert(d.unite(1, 4));
        assert(d.compSize(0) == 4 && d.components == 2);
    }
    // Random test against a brute-force labelling
    mt19937 rng(12345);
    for (int iter = 0; iter < 200; iter++) {
        int n = rng() % 30 + 1;
        DSU d(n);
        vector<int> label(n);
        iota(label.begin(), label.end(), 0);
        for (int op = 0; op < 60; op++) {
            int a = rng() % n, b = rng() % n;
            bool expectMerge = label[a] != label[b];
            assert(d.unite(a, b) == expectMerge);
            int from = label[b], to = label[a];
            for (int& l : label)
                if (l == from) l = to;
            for (int x = 0; x < n; x++) {
                for (int y = 0; y < n; y++) assert(d.same(x, y) == (label[x] == label[y]));
                int cnt = 0;
                for (int y = 0; y < n; y++) cnt += label[y] == label[x];
                assert(d.compSize(x) == cnt);
            }
            set<int> distinctLabels(label.begin(), label.end());
            assert(d.components == (int)distinctLabels.size());
        }
    }
    cout << "dsu: OK\n";
    return 0;
}
