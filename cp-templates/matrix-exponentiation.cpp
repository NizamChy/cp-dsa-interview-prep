/*
 * Template : Matrix exponentiation modulo MOD (linear recurrences, path counting)
 *
 * Usage    : Matrix m(k);  m.a[i][j] = ...;      // k x k matrix, entries in [0, MOD)
 *            Matrix r = m.power(e);              // m^e in O(k^3 log e)
 *            Matrix c = x * y;
 *            fibonacci(n)                        // F(0) = 0, F(1) = 1, n up to 1e18
 * Recipe   : For f(n) = c1 f(n-1) + ... + ck f(n-k): transition matrix T has row 0 = [c1 ... ck] and
 *            T[i][i-1] = 1 for i >= 1. Then [f(n+k-1) ... f(n)]^T = T^n [f(k-1) ... f(0)]^T.
 *            Number of walks of length L from u to v in a graph = (A^L)[u][v], A = adjacency matrix.
 * When     : n is huge (1e18) and the state is small (k <= ~100).
 * Complexity: O(k^3 log e) time, O(k^2) memory.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct Matrix {
    int k;
    vector<vector<long long>> a;
    explicit Matrix(int k_) : k(k_), a(k_, vector<long long>(k_, 0)) {}

    static Matrix identity(int k) {
        Matrix m(k);
        for (int i = 0; i < k; i++) m.a[i][i] = 1;
        return m;
    }
    Matrix operator*(const Matrix& o) const {
        Matrix r(k);
        for (int i = 0; i < k; i++)
            for (int t = 0; t < k; t++) {
                if (a[i][t] == 0) continue;
                for (int j = 0; j < k; j++) r.a[i][j] = (r.a[i][j] + a[i][t] * o.a[t][j]) % MOD;
            }
        return r;
    }
    Matrix power(long long e) const {
        Matrix result = identity(k), base = *this;
        while (e > 0) {
            if (e & 1) result = result * base;
            base = base * base;
            e >>= 1;
        }
        return result;
    }
};

long long fibonacci(long long n) {
    Matrix t(2);
    t.a = {{1, 1}, {1, 0}};
    return t.power(n).a[0][1];  // [[F(n+1), F(n)], [F(n), F(n-1)]]
}

int main() {
    // Fibonacci
    {
        assert(fibonacci(0) == 0 && fibonacci(1) == 1 && fibonacci(2) == 1);
        assert(fibonacci(10) == 55);
        assert(fibonacci(50) == 586268941);    // 12586269025 mod 1e9+7
        assert(fibonacci(1000) == 517691607);  // F(1000) mod 1e9+7
        long long x = 0, y = 1;
        for (int n = 0; n <= 300; n++) {
            assert(fibonacci(n) == x);
            long long z = (x + y) % MOD;
            x = y, y = z;
        }
    }
    // Tribonacci-like recurrence f(n) = 2 f(n-1) + 3 f(n-2) + f(n-3), f(0..2) = 1, 2, 3
    {
        vector<long long> f{1, 2, 3};
        for (int n = 3; n <= 200; n++) f.push_back((2 * f[n - 1] + 3 * f[n - 2] + f[n - 3]) % MOD);
        Matrix t(3);
        t.a = {{2, 3, 1}, {1, 0, 0}, {0, 1, 0}};
        for (int n = 0; n <= 197; n++) {
            Matrix p = t.power(n);
            // [f(n+2), f(n+1), f(n)] = T^n [f(2), f(1), f(0)]
            long long fn = (p.a[2][0] * f[2] + p.a[2][1] * f[1] + p.a[2][2] * f[0]) % MOD;
            assert(fn == f[n]);
        }
    }
    // Walk counting against DP on random small graphs
    {
        mt19937 rng(606);
        for (int iter = 0; iter < 50; iter++) {
            int n = rng() % 5 + 1;
            Matrix adj(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) adj.a[i][j] = rng() % 2;
            int len = rng() % 12;
            Matrix p = adj.power(len);
            for (int s = 0; s < n; s++) {
                vector<long long> ways(n, 0);
                ways[s] = 1;
                for (int step = 0; step < len; step++) {
                    vector<long long> nw(n, 0);
                    for (int u = 0; u < n; u++)
                        for (int v = 0; v < n; v++)
                            if (adj.a[u][v]) nw[v] = (nw[v] + ways[u]) % MOD;
                    ways = nw;
                }
                for (int v = 0; v < n; v++) assert(p.a[s][v] == ways[v]);
            }
        }
    }
    cout << "matrix-exponentiation: OK\n";
    return 0;
}
