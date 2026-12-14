/*
 * File  : 06-worked-examples.cpp
 * Read  : ../04-problem-solving-method.md
 * Shows : the three worked examples from that page, written as functions
 *         and tested with the official samples plus our own edge cases.
 *
 * In a contest you would read the input with cin inside main().
 * Here the logic lives in a function so we can test it without input.
 * This "solve() + tests" habit is also exactly how you work in an interview.
 */
#include <bits/stdc++.h>
using namespace std;

// Example 1 - Codeforces 4A Watermelon
string watermelon(int w) {
    return (w % 2 == 0 && w > 2) ? "YES" : "NO";
}

// Example 2 - Codeforces 1A Theatre Square
long long theatreSquare(long long n, long long m, long long a) {
    long long across = (n + a - 1) / a;   // ceil(n / a)
    long long down = (m + a - 1) / a;     // ceil(m / a)
    return across * down;
}

// Example 3 - CSES 1094 Increasing Array
long long increasingArray(const vector<long long>& x) {
    long long moves = 0, best = x[0];
    for (int i = 1; i < (int)x.size(); i++) {
        if (x[i] < best) moves += best - x[i];   // raise x[i] up to best
        else best = x[i];
    }
    return moves;
}

int main() {
    // Example 1
    assert(watermelon(8) == "YES");     // official sample
    assert(watermelon(1) == "NO");
    assert(watermelon(2) == "NO");      // the trap: 2 = 1 + 1, both odd
    assert(watermelon(3) == "NO");
    assert(watermelon(4) == "YES");
    assert(watermelon(99) == "NO");
    assert(watermelon(100) == "YES");

    // Example 2
    assert(theatreSquare(6, 6, 4) == 4);                              // official sample
    assert(theatreSquare(1, 1, 1) == 1);
    assert(theatreSquare(7, 3, 2) == 8);                              // 4 * 2
    assert(theatreSquare(2, 1, 2) == 1);
    assert(theatreSquare(1000000000, 1000000000, 1) == 1000000000000000000LL);  // needs long long

    // Example 3
    assert(increasingArray({3, 2, 5, 1, 7}) == 5);                    // official sample
    assert(increasingArray({1}) == 0);
    assert(increasingArray({5, 4, 3, 2, 1}) == 10);                   // 1 + 2 + 3 + 4
    assert(increasingArray({1000000000, 1, 1, 1}) == 2999999997LL);   // > INT_MAX

    cout << "06-worked-examples: OK\n";
    return 0;
}
