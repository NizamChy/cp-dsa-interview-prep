/*
 * File  : 04-functions-and-recursion.cpp
 * Read  : ../02-cpp-basics.md, sections 7, 9 and 11
 * Shows : functions, pass by value vs pass by reference, recursion
 *         (factorial, Fibonacci, gcd, fast power, Tower of Hanoi, subsets).
 */
#include <bits/stdc++.h>
using namespace std;

int add(int a, int b) {
    return a + b;
}

void addOneToCopy(int x) {      // gets a COPY; the caller sees no change
    x = x + 1;
    (void)x;
}

void addOneToOriginal(int& x) { // & = reference: works on the caller's variable
    x = x + 1;
}

void mySwap(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

// const& = "read it, don't copy it, don't change it". Good for big vectors/strings.
long long sumOf(const vector<int>& v) {
    long long s = 0;
    for (int x : v) s += x;
    return s;
}

// ---------------- recursion ----------------
// Every recursive function needs (1) a base case and (2) a smaller sub-problem.

long long factorial(int n) {
    if (n <= 1) return 1;            // base case
    return n * factorial(n - 1);     // smaller problem
}

long long fibSlow(int n) {           // calls itself twice -> about 2^n calls. Slow for n > 40!
    if (n < 2) return n;
    return fibSlow(n - 1) + fibSlow(n - 2);
}

long long fibLoop(int n) {           // same answer, n steps
    long long a = 0, b = 1;          // F(0), F(1)
    for (int i = 0; i < n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return a;
}

int myGcd(int a, int b) {            // Euclid: gcd(a, b) = gcd(b, a % b)
    if (b == 0) return a;
    return myGcd(b, a % b);
}

long long power(long long base, int exp) {   // base^exp in about log2(exp) steps
    if (exp == 0) return 1;
    long long half = power(base, exp / 2);
    if (exp % 2 == 0) return half * half;
    return half * half * base;
}

int sumDigits(int n) {
    if (n == 0) return 0;
    return n % 10 + sumDigits(n / 10);
}

// Tower of Hanoi: move n disks from peg `from` to peg `to`, using `via`.
void hanoi(int n, int from, int to, int via, vector<pair<int, int>>& moves) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to, moves);  // move the top n-1 out of the way
    moves.push_back({from, to});         // move the biggest disk
    hanoi(n - 1, via, to, from, moves);  // put the n-1 back on top of it
}

// All binary strings of length n: each position is '0' or '1'.
void allBinary(int n, string& cur, vector<string>& out) {
    if ((int)cur.size() == n) { out.push_back(cur); return; }
    for (char ch : {'0', '1'}) {
        cur.push_back(ch);
        allBinary(n, cur, out);
        cur.pop_back();                   // undo the choice ("backtrack")
    }
}

// CSES Apple Division idea: try putting every apple in group 1 or group 2.
long long bestDiff(const vector<long long>& w, int i, long long g1, long long g2) {
    if (i == (int)w.size()) return llabs(g1 - g2);
    return min(bestDiff(w, i + 1, g1 + w[i], g2),
               bestDiff(w, i + 1, g1, g2 + w[i]));
}

int main() {
    assert(add(2, 3) == 5);

    int x = 10;
    addOneToCopy(x);
    assert(x == 10);                 // unchanged: the function got a copy
    addOneToOriginal(x);
    assert(x == 11);                 // changed: the function got a reference

    int p = 1, q = 2;
    mySwap(p, q);
    assert(p == 2 && q == 1);

    assert(sumOf({1, 2, 3, 4}) == 10);

    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    assert(factorial(20) == 2432902008176640000LL);   // 21! would overflow long long

    assert(fibSlow(10) == 55);
    for (int i = 0; i <= 20; i++) assert(fibSlow(i) == fibLoop(i));
    assert(fibLoop(50) == 12586269025LL);

    assert(myGcd(48, 18) == 6);
    assert(myGcd(17, 5) == 1);
    assert(myGcd(0, 7) == 7);
    assert(myGcd(48, 18) == gcd(48, 18));   // std::gcd from <numeric> agrees

    assert(power(2, 10) == 1024);
    assert(power(3, 5) == 243);
    assert(power(2, 62) == 4611686018427387904LL);

    assert(sumDigits(12345) == 15);

    vector<pair<int, int>> moves;
    hanoi(2, 1, 3, 2, moves);
    assert((moves == vector<pair<int, int>>{{1, 2}, {1, 3}, {2, 3}}));
    moves.clear();
    hanoi(3, 1, 3, 2, moves);
    assert(moves.size() == 7);              // 2^3 - 1
    moves.clear();
    hanoi(10, 1, 3, 2, moves);
    assert(moves.size() == 1023);           // 2^10 - 1

    vector<string> bins;
    string cur;
    allBinary(3, cur, bins);
    assert(bins.size() == 8);
    assert(bins.front() == "000" && bins.back() == "111");

    assert(bestDiff({3, 2, 7, 4, 1}, 0, 0, 0) == 1);   // 7+1 = 8 vs 3+2+4 = 9
    assert(bestDiff({5}, 0, 0, 0) == 5);

    cout << "04-functions-and-recursion: OK\n";
    return 0;
}
