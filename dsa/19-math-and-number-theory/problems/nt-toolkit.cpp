/*
 * Problem : Number-theory toolkit (not a LeetCode problem)
 * Link    : https://cp-algorithms.com/algebra/
 * Pattern : Math & Number Theory
 * Level   : Reference
 *
 * Task    : The small set of number-theory routines that interview and contest problems keep
 *           reusing, each with a self-test (most against a brute force).
 * Idea    : * gcd by Euclid: gcd(a, b) = gcd(b, a mod b) because any common divisor of a and b
 *             also divides a - k*b; the remainder shrinks at least by half every two steps.
 *           * Extended Euclid carries the coefficients back up the recursion so a*x + b*y = g.
 *           * Fast power squares the base and multiplies it in for each 1 bit of the exponent.
 *           * Fermat: for prime p and a not divisible by p, a^(p-1) = 1 (mod p), so
 *             a^(p-2) is the inverse of a. For non-prime moduli use extended Euclid.
 *           * nCr mod p = n! * inv(r!) * inv((n-r)!) with factorial tables built once.
 *           * Sieve with smallest prime factor: spf[x] lets us factor x in O(log x).
 *           * Euler phi(n) = n * prod(1 - 1/p) over distinct primes p dividing n.
 * Time    : gcd O(log); pow O(log e); tables O(N); sieve O(N log log N); factor O(log x)
 * Space   : O(N) for tables
 * Pitfalls: Products of two values < mod overflow 32 bits (use long long) and 64-bit mods need
 *           __int128; negative % in C++ stays negative; Fermat inverse only for prime mod and
 *           a % p != 0; powMod(x, 0, 1) must be 0, not 1.
 */
#include <bits/stdc++.h>
using namespace std;

namespace nt {
using ll = long long;
using ull = unsigned long long;

ll gcdLL(ll a, ll b) {
    a = llabs(a); b = llabs(b);
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

ll lcmLL(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return llabs(a / gcdLL(a, b) * b);  // divide first to delay overflow
}

// Returns g = gcd(a, b) and fills x, y with a*x + b*y = g.
ll extGcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// (base^e) mod m for m up to ~3e9 (products stay below 2^63).
ll powMod(ll base, ll e, ll m) {
    ll r = 1 % m;
    base %= m;
    if (base < 0) base += m;
    while (e > 0) {
        if (e & 1) r = r * base % m;
        base = base * base % m;
        e >>= 1;
    }
    return r;
}

// a*b mod m for 64-bit m without overflow.
ull mulMod64(ull a, ull b, ull m) { return static_cast<ull>((unsigned __int128)a * b % m); }

ll invFermat(ll a, ll p) { return powMod(a, p - 2, p); }  // p prime, a % p != 0

// Inverse modulo any m with gcd(a, m) = 1; returns -1 if it does not exist.
ll invExtGcd(ll a, ll m) {
    ll x, y;
    ll g = extGcd(((a % m) + m) % m, m, x, y);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

struct Combinatorics {
    ll mod;
    vector<ll> fact, invFact;
    Combinatorics(int maxN, ll primeMod) : mod(primeMod), fact(maxN + 1), invFact(maxN + 1) {
        fact[0] = 1;
        for (int i = 1; i <= maxN; ++i) fact[i] = fact[i - 1] * i % mod;
        invFact[maxN] = invFermat(fact[maxN], mod);
        for (int i = maxN; i > 0; --i) invFact[i - 1] = invFact[i] * i % mod;  // 1/(i-1)! = i/i!
    }
    ll nCr(int n, int r) const {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[r] % mod * invFact[n - r] % mod;
    }
};

vector<bool> sieve(int n) {  // isPrime[0..n]
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;
    for (ll p = 2; p * p <= n; ++p)
        if (isPrime[p])
            for (ll q = p * p; q <= n; q += p) isPrime[q] = false;
    return isPrime;
}

vector<int> smallestPrimeFactor(int n) {  // spf[x] for 2 <= x <= n
    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i)
        if (spf[i] == 0)
            for (int j = i; j <= n; j += i)
                if (spf[j] == 0) spf[j] = i;
    return spf;
}

vector<int> factorize(int x, const vector<int>& spf) {  // primes with multiplicity, ascending
    vector<int> f;
    while (x > 1) { f.push_back(spf[x]); x /= spf[x]; }
    return f;
}

ll phi(ll n) {  // Euler's totient by trial division, O(sqrt n)
    ll result = n;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p) continue;
        while (n % p == 0) n /= p;
        result -= result / p;
    }
    if (n > 1) result -= result / n;
    return result;
}

vector<int> phiSieve(int n) {  // phi[0..n]
    vector<int> ph(n + 1);
    iota(ph.begin(), ph.end(), 0);
    for (int i = 2; i <= n; ++i)
        if (ph[i] == i)  // i is prime: untouched so far
            for (int j = i; j <= n; j += i) ph[j] -= ph[j] / i;
    return ph;
}

// Geometry: cross product of (b - a) x (c - a). > 0 left turn (counter-clockwise), < 0 right, 0 collinear.
ll cross(ll ax, ll ay, ll bx, ll by, ll cx, ll cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}
}  // namespace nt

int main() {
    using namespace nt;
    const ll MOD = 1000000007LL;

    // gcd / lcm
    assert(gcdLL(12, 18) == 6);
    assert(gcdLL(0, 7) == 7);
    assert(gcdLL(-12, 18) == 6);
    assert(lcmLL(4, 6) == 12);
    assert(lcmLL(0, 5) == 0);
    assert(lcmLL(1000000000LL, 999999999LL) == 999999999000000000LL);

    // extended Euclid
    for (ll a : {240LL, 46LL, 0LL, 17LL, 99LL})
        for (ll b : {46LL, 240LL, 5LL, 1LL, 81LL}) {
            ll x, y;
            ll g = extGcd(a, b, x, y);
            assert(g == gcdLL(a, b));
            assert(a * x + b * y == g);
        }

    // fast power
    assert(powMod(2, 10, MOD) == 1024);
    assert(powMod(3, 0, 7) == 1);
    assert(powMod(5, 3, 1) == 0);                          // edge: mod 1
    assert(powMod(-2, 3, 7) == 6);                         // -8 mod 7
    assert(powMod(2, 1000000000000000000LL, MOD) == 719476260);
    for (ll a = 1; a <= 100; ++a) assert(powMod(a, MOD - 1, MOD) == 1);  // Fermat's little theorem
    assert(mulMod64(999999999999999989ULL, 987654321987654321ULL, 1000000000000000003ULL)
           == 172839492172839548ULL);

    // modular inverses
    assert(invFermat(3, 7) == 5);
    for (ll a = 1; a <= 1000; ++a) assert(a * invFermat(a, MOD) % MOD == 1);
    assert(invExtGcd(3, 10) == 7);                         // composite modulus
    assert(invExtGcd(4, 10) == -1);                        // gcd 2: no inverse

    // nCr mod p vs Pascal's triangle
    {
        Combinatorics C(1000, MOD);
        assert(C.nCr(5, 2) == 10);
        assert(C.nCr(10, 0) == 1);
        assert(C.nCr(5, 6) == 0);                          // edge: r > n
        assert(C.nCr(1000, 500) == 159835829);
        vector<vector<ll>> pascal(201, vector<ll>(201, 0));
        for (int n = 0; n <= 200; ++n) {
            pascal[n][0] = 1;
            for (int r = 1; r <= n; ++r) pascal[n][r] = (pascal[n - 1][r - 1] + pascal[n - 1][r]) % MOD;
            for (int r = 0; r <= n; ++r) assert(C.nCr(n, r) == pascal[n][r]);
        }
    }

    // sieve and factorization vs trial division
    {
        const int N = 2000;
        vector<bool> isPrime = sieve(N);
        vector<int> spf = smallestPrimeFactor(N);
        for (int x = 0; x <= N; ++x) {
            bool trial = x >= 2;
            for (int d = 2; d * d <= x; ++d) if (x % d == 0) { trial = false; break; }
            assert(isPrime[x] == trial);
        }
        assert((factorize(360, spf) == vector<int>{2, 2, 2, 3, 3, 5}));
        assert((factorize(97, spf) == vector<int>{97}));
        assert(factorize(1, spf).empty());
        for (int x = 2; x <= N; ++x) {
            vector<int> f = factorize(x, spf);
            long long prod = 1;
            for (int p : f) { assert(isPrime[p]); prod *= p; }
            assert(prod == x);
            assert(is_sorted(f.begin(), f.end()));
        }
    }

    // Euler phi: closed form, sieve and gcd brute force agree
    {
        assert(phi(1) == 1);
        assert(phi(9) == 6);
        assert(phi(36) == 12);
        assert(phi(97) == 96);
        vector<int> ph = phiSieve(2000);
        for (int n = 1; n <= 2000; ++n) assert(ph[n] == phi(n));
        for (int n = 1; n <= 300; ++n) {
            int coprime = 0;
            for (int k = 1; k <= n; ++k) if (gcdLL(k, n) == 1) ++coprime;
            assert(coprime == phi(n));
        }
    }

    // orientation
    assert(cross(0, 0, 1, 0, 1, 1) > 0);   // counter-clockwise
    assert(cross(0, 0, 1, 0, 1, -1) < 0);  // clockwise
    assert(cross(0, 0, 1, 1, 3, 3) == 0);  // collinear

    cout << "nt-toolkit: OK\n";
}
