/*
 * Template : Primes and factorization
 *            - Linear sieve with smallest prime factor (spf): primes up to N, factorize any x <= N in O(log x)
 *            - Euler phi and divisor count from the factorization
 *            - Trial division for a single x up to ~1e12 (O(sqrt x))
 *            - Deterministic Miller-Rabin primality test and Pollard's rho for 64-bit numbers
 *
 * Usage    : Sieve sv(1000000);  sv.primes, sv.spf[x], sv.factorize(x) -> {(p, e), ...}
 *            trialFactorize(x)   -> {(p, e), ...}
 *            isPrime64(n)        -> exact for every n < 2^64 (bases 2..37)
 *            factorize64(n)      -> sorted prime factors with repetition, for n < 2^63
 * When     : Count primes, prime factor queries, number of divisors, gcd/lcm problems, phi for
 *            modular exponent reduction, factoring numbers up to 1e18.
 * Complexity: sieve O(N); spf factorization O(log x); trial division O(sqrt x);
 *            Miller-Rabin O(12 log n) multiplications; Pollard's rho ~O(n^(1/4)) expected per factor.
 */
#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

struct Sieve {
    vector<int> spf, primes;
    explicit Sieve(int n) : spf(n + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || (long long)i * p > n) break;
                spf[i * p] = p;
            }
        }
    }
    vector<pair<int, int>> factorize(int x) const {  // x >= 1
        vector<pair<int, int>> f;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            f.push_back({p, e});
        }
        return f;
    }
};

vector<pair<long long, int>> trialFactorize(long long x) {  // x >= 1
    vector<pair<long long, int>> f;
    for (long long p = 2; p * p <= x; p++)
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) x /= p, e++;
            f.push_back({p, e});
        }
    if (x > 1) f.push_back({x, 1});
    return f;
}

template <class T>
long long eulerPhi(const vector<pair<T, int>>& f, long long x) {
    long long r = x;
    for (auto& pe : f) r = r / pe.first * (pe.first - 1);
    return r;
}
template <class T>
long long divisorCount(const vector<pair<T, int>>& f) {
    long long r = 1;
    for (auto& pe : f) r *= pe.second + 1;
    return r;
}

u64 mulmod64(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
u64 powmod64(u64 a, u64 e, u64 m) {
    u64 r = 1;
    a %= m;
    while (e > 0) {
        if (e & 1) r = mulmod64(r, a, m);
        a = mulmod64(a, a, m);
        e >>= 1;
    }
    return r;
}

bool isPrime64(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, s++;
    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {  // here n > 37, so a < n
        u64 x = powmod64(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mulmod64(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

u64 pollardRho(u64 n) {  // n composite; returns a non-trivial divisor
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(712367);
    while (true) {
        u64 x = rng() % (n - 2) + 2, y = x, c = rng() % (n - 1) + 1, d = 1;
        auto f = [&](u64 v) { return (mulmod64(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = std::gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;  // d == n: unlucky cycle, retry with a new c
    }
}

void factorRec(u64 n, vector<u64>& out) {
    if (n == 1) return;
    if (isPrime64(n)) {
        out.push_back(n);
        return;
    }
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})  // peel tiny factors quickly
        if (n % p == 0) {
            out.push_back(p);
            factorRec(n / p, out);
            return;
        }
    u64 d = pollardRho(n);
    factorRec(d, out);
    factorRec(n / d, out);
}
vector<u64> factorize64(u64 n) {
    vector<u64> out;
    factorRec(n, out);
    sort(out.begin(), out.end());
    return out;
}

int main() {
    // Sieve
    {
        Sieve sv(1000000);
        assert(sv.primes.size() == 78498);
        int below100 = 0;
        for (int p : sv.primes) below100 += p < 100;
        assert(below100 == 25);
        assert(sv.spf[91] == 7 && sv.spf[97] == 97 && sv.spf[1000000] == 2);
        auto f = sv.factorize(360);  // 2^3 * 3^2 * 5
        assert((f == vector<pair<int, int>>{{2, 3}, {3, 2}, {5, 1}}));
        assert(eulerPhi(sv.factorize(36), 36) == 12);
        assert(eulerPhi(sv.factorize(97), 97) == 96);
        assert(divisorCount(sv.factorize(36)) == 9);
        assert(sv.factorize(1).empty());
        // spf factorization agrees with trial division, and phi/d agree with brute force
        for (int x = 1; x <= 3000; x++) {
            auto a = sv.factorize(x);
            auto b = trialFactorize(x);
            assert(a.size() == b.size());
            for (size_t i = 0; i < a.size(); i++) assert(a[i].first == b[i].first && a[i].second == b[i].second);
            if (x <= 500) {
                int phi = 0, divs = 0;
                for (int y = 1; y <= x; y++) {
                    phi += std::gcd(x, y) == 1;
                    divs += x % y == 0;
                }
                assert(eulerPhi(a, x) == phi && divisorCount(a) == divs);
            }
        }
    }
    // Trial division on a bigger number
    {
        auto f = trialFactorize(600851475143LL);  // 71 * 839 * 1471 * 6857
        assert((f == vector<pair<long long, int>>{{71, 1}, {839, 1}, {1471, 1}, {6857, 1}}));
    }
    // Miller-Rabin and Pollard's rho
    {
        assert(isPrime64(2) && isPrime64(3) && isPrime64(37) && isPrime64(41));
        assert(!isPrime64(0) && !isPrime64(1) && !isPrime64(4) && !isPrime64(561));  // 561 Carmichael
        assert(isPrime64(1000000007ULL) && isPrime64(998244353ULL));
        assert(isPrime64(2305843009213693951ULL));   // 2^61 - 1
        assert(!isPrime64(3215031751ULL));            // strong pseudoprime to bases 2, 3, 5, 7
        Sieve sv(20000);
        vector<bool> isP(20001, false);
        for (int p : sv.primes) isP[p] = true;
        for (int x = 0; x <= 20000; x++) assert(isPrime64(x) == isP[x]);

        assert((factorize64(998244359987710471ULL) == vector<u64>{998244353ULL, 1000000007ULL}));
        assert((factorize64(600851475143ULL) == vector<u64>{71, 839, 1471, 6857}));
        vector<u64> big = factorize64(1000000000000000000ULL);  // 2^18 * 5^18
        assert(big.size() == 36 && count(big.begin(), big.end(), 2ULL) == 18);
        mt19937_64 rng(42);
        for (int i = 0; i < 200; i++) {
            u64 x = rng() % 10000000000ULL + 1;  // up to 1e10: compare with trial division
            vector<u64> fr = factorize64(x), ft;
            for (auto [p, e] : trialFactorize((long long)x))
                for (int k = 0; k < e; k++) ft.push_back((u64)p);
            assert(fr == ft);
        }
    }
    cout << "sieve-and-factorization: OK\n";
    return 0;
}
