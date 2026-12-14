/*
 * Problem : Count Primes (LeetCode 204)
 * Link    : https://leetcode.com/problems/count-primes/
 * Pattern : Number theory (Sieve of Eratosthenes)
 * Level   : Medium
 *
 * Task    : Count the primes strictly smaller than n.
 * Idea    : Trial division of every number is O(n sqrt n). The sieve instead crosses out the
 *           multiples of each prime p, starting at p*p: any smaller multiple k*p with k < p has a
 *           prime factor < p and was already crossed out. A number that survives has no prime
 *           factor below it, so it is prime. Outer loop stops at sqrt(n) for the same reason.
 * Time    : O(n log log n)      Space : O(n)
 * Pitfalls: "strictly less than n"; n = 0, 1, 2 return 0; p*p overflow in int for big n (use
 *           long long or compare p <= n / p).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countPrimes(int n) {
        if (n < 3) return 0;
        vector<char> composite(n, 0);
        int primes = 0;
        for (long long p = 2; p < n; ++p) {
            if (composite[p]) continue;
            ++primes;
            for (long long q = p * p; q < n; q += p) composite[q] = 1;
        }
        return primes;
    }
};

int main() {
    Solution s;
    assert(s.countPrimes(10) == 4);       // 2 3 5 7
    assert(s.countPrimes(0) == 0);        // edge
    assert(s.countPrimes(1) == 0);
    assert(s.countPrimes(2) == 0);        // 2 itself is excluded
    assert(s.countPrimes(3) == 1);
    assert(s.countPrimes(100) == 25);
    assert(s.countPrimes(1000000) == 78498);
    cout << "0204-count-primes: OK\n";
}
