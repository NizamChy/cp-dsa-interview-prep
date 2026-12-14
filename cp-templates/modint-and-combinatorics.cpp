/*
 * Template : Modular integer (ModInt) + factorial-based combinatorics (nCr, nPr, Catalan, stars and bars)
 *
 * Usage    : using mint = ModInt<1000000007>;     // or ModInt<998244353>
 *            mint a = 5, b = 3;  a + b, a - b, a * b, a / b (MOD must be prime for /), a.pow(e), a.inv()
 *            Combinatorics comb(N);               // precompute up to N in O(N)
 *            comb.C(n, k), comb.P(n, k), comb.catalan(n), comb.starsAndBars(items, bins)
 *            modInverse(a, m)                     // extended Euclid, works for ANY m with gcd(a, m) = 1
 * When     : "Answer modulo 1e9+7", counting paths / arrangements, probabilities as p * q^-1 mod p.
 * Complexity: + - * O(1); pow / inv / division O(log MOD); C(n, k) O(1) after O(N) precomputation.
 * Pitfalls : Take long long before multiplying; never divide modded numbers directly, multiply by the inverse;
 *            Fermat inverse a^(p-2) needs p prime and a % p != 0.
 */
#include <bits/stdc++.h>
using namespace std;

template <int MOD>
struct ModInt {
    int v;
    ModInt(long long x = 0) {
        x %= MOD;
        if (x < 0) x += MOD;
        v = (int)x;
    }
    ModInt& operator+=(const ModInt& o) {
        v += o.v;
        if (v >= MOD) v -= MOD;
        return *this;
    }
    ModInt& operator-=(const ModInt& o) {
        v -= o.v;
        if (v < 0) v += MOD;
        return *this;
    }
    ModInt& operator*=(const ModInt& o) {
        v = (int)((long long)v * o.v % MOD);
        return *this;
    }
    ModInt pow(long long e) const {
        ModInt result(1), base(*this);
        while (e > 0) {
            if (e & 1) result *= base;
            base *= base;
            e >>= 1;
        }
        return result;
    }
    ModInt inv() const { return pow(MOD - 2); }
    ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }
    ModInt operator-() const { return ModInt(0) - *this; }

    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
    friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
    friend bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }
    friend ostream& operator<<(ostream& os, const ModInt& a) { return os << a.v; }
};
using mint = ModInt<1000000007>;

struct Combinatorics {
    vector<mint> fact, invFact;
    explicit Combinatorics(int n) : fact(n + 1), invFact(n + 1) {
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
        invFact[n] = fact[n].inv();
        for (int i = n; i > 0; i--) invFact[i - 1] = invFact[i] * i;
    }
    mint C(int n, int k) const {
        if (n < 0 || k < 0 || k > n) return 0;
        return fact[n] * invFact[k] * invFact[n - k];
    }
    mint P(int n, int k) const {
        if (n < 0 || k < 0 || k > n) return 0;
        return fact[n] * invFact[n - k];
    }
    mint catalan(int n) const { return C(2 * n, n) - C(2 * n, n + 1); }
    // ways to put `items` identical balls into `bins` distinct boxes (boxes may be empty)
    mint starsAndBars(int items, int bins) const { return C(items + bins - 1, bins - 1); }
};

// Inverse of a modulo m for any m (not necessarily prime); returns -1 if gcd(a, m) != 1.
long long modInverse(long long a, long long m) {
    long long g = m, x = 0, x1 = 1, a1 = ((a % m) + m) % m;
    // invariant: x1 * a == a1 (mod m), x * a == g (mod m)
    while (a1 != 0) {
        long long q = g / a1;
        long long t = g - q * a1;
        g = a1, a1 = t;
        t = x - q * x1;
        x = x1, x1 = t;
    }
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

int main() {
    // ModInt basics
    {
        mint a = 5, b = 3;
        assert((a + b).v == 8 && (a - b).v == 2 && (b - a).v == 1000000005 && (a * b).v == 15);
        assert(mint(2).inv().v == 500000004);
        assert((a / b) * b == a);
        assert(mint(-1).v == 1000000006);
        assert((-a).v == 1000000002);
        assert(mint(2).pow(10).v == 1024);
        assert(mint(1000000006) * mint(1000000006) == mint(1));  // (-1) * (-1)
        mint f = 1;
        for (int i = 1; i <= 20; i++) f *= i;
        assert(f.v == 146326063);  // 20! mod 1e9+7
    }
    // Combinatorics against Pascal's triangle
    {
        Combinatorics comb(200);
        assert(comb.C(5, 2).v == 10 && comb.C(10, 3).v == 120 && comb.C(3, 5).v == 0);
        assert(comb.P(5, 2).v == 20);
        assert(comb.C(100, 50).v == 538992043);
        int cat[] = {1, 1, 2, 5, 14, 42, 132};
        for (int i = 0; i < 7; i++) assert(comb.catalan(i).v == cat[i]);
        assert(comb.starsAndBars(3, 2).v == 4);  // (0,3) (1,2) (2,1) (3,0)
        vector<vector<mint>> pas(61, vector<mint>(61, 0));
        for (int n = 0; n <= 60; n++) {
            pas[n][0] = 1;
            for (int k = 1; k <= n; k++) pas[n][k] = pas[n - 1][k - 1] + (k <= n - 1 ? pas[n - 1][k] : mint(0));
            for (int k = 0; k <= n; k++) assert(comb.C(n, k) == pas[n][k]);
        }
    }
    // Fermat inverse and extended-Euclid inverse agree; non-prime modulus
    {
        mt19937 rng(10007);
        for (int i = 0; i < 1000; i++) {
            long long x = rng() % 1000000006 + 1;
            assert(mint(x) * mint(x).inv() == mint(1));
            assert(modInverse(x, 1000000007) == mint(x).inv().v);
        }
        assert(modInverse(3, 10) == 7);    // 3 * 7 = 21 = 1 (mod 10)
        assert(modInverse(4, 10) == -1);   // gcd 2
        assert(modInverse(-3, 10) == 3);   // -3 * 3 = -9 = 1 (mod 10)
        for (int m = 2; m <= 60; m++)
            for (int a = 1; a < m; a++) {
                long long inv = modInverse(a, m);
                if (std::gcd(a, m) == 1) assert(inv >= 0 && inv < m && a * inv % m == 1);
                else assert(inv == -1);
            }
    }
    cout << "modint-and-combinatorics: OK\n";
    return 0;
}
