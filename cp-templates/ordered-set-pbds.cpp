/*
 * Template : Ordered set / ordered multiset with GNU policy-based data structures (g++ only)
 *
 * Usage    : ordered_set<int> s;   s.insert(x);  s.erase(x);
 *            *s.find_by_order(k)   -> k-th smallest element (0-indexed); s.end() if k >= size
 *            s.order_of_key(x)     -> number of elements strictly less than x
 *            Multiset trick: store pair<value, uniqueId>; order_of_key({x, -1}) counts elements < x
 *            (ids are >= 0), order_of_key({x, INT_MAX}) counts elements <= x.
 * When     : "k-th smallest in a dynamic set", "how many elements less than x so far" (inversion count,
 *            Count of Smaller Numbers After Self LeetCode 315), sliding-window median.
 *            Not available on LeetCode's clang/MSVC judges: in interviews use a Fenwick tree instead.
 * Complexity: O(log n) per operation (red-black tree with subtree sizes).
 * Pitfalls : ordered_set ignores duplicates (it is a set). Use less_equal<T> only if you never erase.
 */
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template <class T>
using ordered_multiset = ordered_set<pair<T, int>>;  // (value, unique id)

long long countInversions(const vector<int>& a) {
    ordered_multiset<int> s;
    long long inv = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        // elements already inserted that are strictly greater than a[i]
        inv += i - (long long)s.order_of_key(make_pair(a[i], INT_MAX));
        s.insert(make_pair(a[i], i));
    }
    return inv;
}

int main() {
    // Hand test
    {
        ordered_set<int> s;
        for (int x : {5, 1, 9, 3, 5, 7}) s.insert(x);  // duplicate 5 ignored -> {1, 3, 5, 7, 9}
        assert(s.size() == 5);
        assert(*s.find_by_order(0) == 1 && *s.find_by_order(2) == 5 && *s.find_by_order(4) == 9);
        assert(s.find_by_order(5) == s.end());
        assert(s.order_of_key(5) == 2 && s.order_of_key(6) == 3 && s.order_of_key(100) == 5);
        s.erase(5);
        assert(*s.find_by_order(2) == 7 && s.order_of_key(7) == 2);
        assert(countInversions({3, 1, 2, 5, 4}) == 3);
        assert(countInversions({2, 2, 1}) == 2);
    }
    // Random test against a sorted vector
    mt19937 rng(9001);
    {
        ordered_multiset<int> s;
        vector<int> brute;
        int nextId = 0;
        map<int, vector<int>> ids;  // value -> ids currently stored
        for (int op = 0; op < 4000; op++) {
            int x = rng() % 50;
            if (brute.empty() || rng() % 3 != 0) {
                s.insert(make_pair(x, nextId));
                ids[x].push_back(nextId++);
                brute.insert(upper_bound(brute.begin(), brute.end(), x), x);
            } else {
                int y = brute[rng() % brute.size()];
                s.erase(make_pair(y, ids[y].back()));
                ids[y].pop_back();
                brute.erase(lower_bound(brute.begin(), brute.end(), y));
            }
            assert(s.size() == brute.size());
            if (brute.empty()) continue;
            int k = rng() % brute.size();
            assert(s.find_by_order(k)->first == brute[k]);
            int q = (int)(rng() % 52) - 1;
            long long cntLess = lower_bound(brute.begin(), brute.end(), q) - brute.begin();
            long long cntLessEq = upper_bound(brute.begin(), brute.end(), q) - brute.begin();
            assert((long long)s.order_of_key(make_pair(q, -1)) == cntLess);
            assert((long long)s.order_of_key(make_pair(q, INT_MAX)) == cntLessEq);
        }
    }
    // Inversions against O(n^2)
    for (int iter = 0; iter < 100; iter++) {
        int n = rng() % 40;
        vector<int> a(n);
        for (auto& v : a) v = rng() % 10;
        long long expect = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) expect += a[i] > a[j];
        assert(countInversions(a) == expect);
    }
    cout << "ordered-set-pbds: OK\n";
    return 0;
}
