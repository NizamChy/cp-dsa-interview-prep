/*
 * Template : Binary search patterns that never loop forever
 *
 *   firstTrue(lo, hi, pred)  : pred is F F ... F T T ... T on [lo, hi]; returns the first T, or hi + 1 if none
 *   lastTrue(lo, hi, pred)   : pred is T T ... T F F ... F on [lo, hi]; returns the last T, or lo - 1 if none
 *   realSearch(lo, hi, pred) : real-valued version, fixed iteration count (no epsilon headaches)
 *
 * Binary search on the answer: write check(x) = "is x feasible?", make sure it is monotone, then
 *   minimum feasible = firstTrue(lo, hi, check), maximum feasible = lastTrue(lo, hi, check).
 *   Examples: Koko Eating Bananas (875), Capacity To Ship Packages (1011), Split Array Largest Sum (410),
 *   Minimum days to make bouquets (1482), Median of two sorted arrays (4, search on partition).
 * STL     : lower_bound = first >= x, upper_bound = first > x, equal_range, count = upper - lower.
 * Complexity: O(log(hi - lo)) calls of pred.
 * Pitfalls : mid = lo + (hi - lo) / 2 (no overflow); in lastTrue round mid UP, otherwise lo = mid loops forever;
 *            check overflow inside pred (mid * mid can exceed long long if hi is too big).
 */
#include <bits/stdc++.h>
using namespace std;

template <class F>
long long firstTrue(long long lo, long long hi, F pred) {
    hi++;  // hi + 1 is a virtual "true"
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

template <class F>
long long lastTrue(long long lo, long long hi, F pred) {
    lo--;  // lo - 1 is a virtual "true"
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (pred(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

template <class F>
double realSearch(double lo, double hi, F pred, int iterations = 100) {  // first x with pred(x) true
    for (int i = 0; i < iterations; i++) {
        double mid = (lo + hi) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid;
    }
    return hi;
}

long long isqrt(long long x) {  // floor(sqrt(x)) for 0 <= x <= 4e18
    return lastTrue(0, 2000000000LL, [&](long long m) { return m * m <= x; });
}

// LeetCode 1011: least ship capacity to deliver all packages (in order) within `days` days.
long long shipWithinDays(const vector<int>& weights, int days) {
    long long lo = *max_element(weights.begin(), weights.end());
    long long hi = accumulate(weights.begin(), weights.end(), 0LL);
    auto feasible = [&](long long cap) {
        int need = 1;
        long long load = 0;
        for (int w : weights) {
            if (load + w > cap) need++, load = 0;
            load += w;
        }
        return need <= days;
    };
    return firstTrue(lo, hi, feasible);
}

int main() {
    // firstTrue / lastTrue against linear scans on random monotone predicates
    mt19937 rng(73);
    for (int iter = 0; iter < 2000; iter++) {
        long long lo = (long long)(rng() % 41) - 20, hi = lo + (long long)(rng() % 30) - 1;  // may be empty
        long long cut = lo + (long long)(rng() % 35) - 2;
        auto ge = [&](long long x) { return x >= cut; };  // F..F T..T
        auto le = [&](long long x) { return x <= cut; };  // T..T F..F
        long long expectFirst = hi + 1, expectLast = lo - 1;
        for (long long x = lo; x <= hi; x++)
            if (ge(x)) { expectFirst = x; break; }
        for (long long x = hi; x >= lo; x--)
            if (le(x)) { expectLast = x; break; }
        assert(firstTrue(lo, hi, ge) == expectFirst);
        assert(lastTrue(lo, hi, le) == expectLast);
    }
    // Integer square root
    for (long long x = 0; x <= 10000; x++) {
        long long r = isqrt(x);
        assert(r * r <= x && (r + 1) * (r + 1) > x);
    }
    assert(isqrt(1000000000000000000LL) == 1000000000LL);
    assert(isqrt(999999999999999999LL) == 999999999LL);
    // Real-valued: cube root of 27 and sqrt(2)
    {
        double c = realSearch(0, 30, [](double x) { return x * x * x >= 27; });
        assert(fabs(c - 3.0) < 1e-9);
        double s = realSearch(0, 2, [](double x) { return x * x >= 2; });
        assert(fabs(s - sqrt(2.0)) < 1e-9);
    }
    // Binary search on the answer
    assert(shipWithinDays({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) == 15);
    assert(shipWithinDays({3, 2, 2, 4, 1, 4}, 3) == 6);
    assert(shipWithinDays({1, 2, 3, 1, 1}, 4) == 3);
    // STL reminders
    {
        vector<int> a{1, 2, 2, 2, 5, 7};
        assert(lower_bound(a.begin(), a.end(), 2) - a.begin() == 1);
        assert(upper_bound(a.begin(), a.end(), 2) - a.begin() == 4);
        assert(lower_bound(a.begin(), a.end(), 6) - a.begin() == 5);
        assert(upper_bound(a.begin(), a.end(), 7) == a.end());
    }
    cout << "binary-search-templates: OK\n";
    return 0;
}
