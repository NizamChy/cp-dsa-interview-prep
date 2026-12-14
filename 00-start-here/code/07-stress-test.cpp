/*
 * File  : 07-stress-test.cpp
 * Read  : ../03-how-online-judges-work.md, section "How to debug a Wrong Answer"
 * Shows : a stress test. We compare a fast solution with a slow-but-obviously-correct
 *         brute force on many small random inputs. If they ever disagree, we have
 *         found a failing test case that we can study by hand.
 *
 * Problem: maximum sum of a non-empty contiguous subarray.
 */
#include <bits/stdc++.h>
using namespace std;

// Brute force: try every subarray. O(n^2). Too slow for n = 2*10^5, but surely correct.
long long brute(const vector<int>& a) {
    long long best = LLONG_MIN;
    for (int i = 0; i < (int)a.size(); i++) {
        long long sum = 0;
        for (int j = i; j < (int)a.size(); j++) {
            sum += a[j];
            best = max(best, sum);
        }
    }
    return best;
}

// Fast and correct (Kadane's algorithm). O(n).
long long kadane(const vector<int>& a) {
    long long best = LLONG_MIN, cur = 0;
    for (int x : a) {
        cur = max((long long)x, cur + x);   // extend the old subarray or start fresh at x
        best = max(best, cur);
    }
    return best;
}

// Fast but BUGGY: starting best at 0 secretly allows the empty subarray.
long long kadaneBuggy(const vector<int>& a) {
    long long best = 0, cur = 0;
    for (int x : a) {
        cur = max(0LL, cur + x);
        best = max(best, cur);
    }
    return best;
}

int main() {
    // Hand-made tests first.
    assert(kadane({1, -2, 3, 4, -1}) == 7);   // 3 + 4
    assert(kadane({-3, -1, -2}) == -1);       // all negative: pick the largest one
    assert(kadane({5}) == 5);
    assert(kadane({2, -1, 2}) == 3);

    // Random small tests. A FIXED seed makes every run identical, so a failure can be repeated.
    mt19937 rng(12345);
    uniform_int_distribution<int> lenDist(1, 6), valDist(-5, 5);
    auto randomArray = [&]() {
        vector<int> a(lenDist(rng));
        for (int& x : a) x = valDist(rng);
        return a;
    };

    for (int t = 0; t < 1000; t++) {
        vector<int> a = randomArray();
        assert(brute(a) == kadane(a));        // the correct solution never disagrees
    }

    // Now let the stress test hunt the bug in kadaneBuggy.
    bool found = false;
    vector<int> counterexample;
    for (int t = 0; t < 1000 && !found; t++) {
        vector<int> a = randomArray();
        if (brute(a) != kadaneBuggy(a)) {
            found = true;
            counterexample = a;
        }
    }
    assert(found);
    // Looking at the counterexample tells us the bug: every number in it is negative.
    assert(all_of(counterexample.begin(), counterexample.end(), [](int x) { return x < 0; }));

    cout << "07-stress-test: OK\n";
    return 0;
}
