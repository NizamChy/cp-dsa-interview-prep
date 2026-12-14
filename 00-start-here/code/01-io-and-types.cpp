/*
 * File  : 01-io-and-types.cpp
 * Read  : ../02-cpp-basics.md, sections 1 and 2
 * Shows : reading input, printing output, int vs long long, overflow,
 *         integer division, double precision, characters.
 *
 * Note  : Real contest code reads from cin. This file must run with no input
 *         (CI runs it automatically), so it "fakes" input with istringstream.
 *         An istringstream works exactly like cin, but reads from a string.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // ---------------- 1. Reading input ----------------
    istringstream in("3 4\nhello 2.5\n");
    int a, b;
    in >> a >> b;                 // >> skips spaces and newlines for you
    string word;
    double x;
    in >> word >> x;
    assert(a == 3 && b == 4);
    assert(word == "hello");      // >> reads a string only up to the next space
    assert(x == 2.5);

    // Reading "until the input ends": the loop stops when >> fails.
    istringstream many("5 1 9 2");
    int v, total = 0, cnt = 0;
    while (many >> v) {
        total += v;
        cnt++;
    }
    assert(cnt == 4 && total == 17);

    // getline reads a whole line, spaces included.
    istringstream lines("hello world\nsecond line\n");
    string line;
    getline(lines, line);
    assert(line == "hello world");

    // Common mistake: >> followed by getline.
    // After ">> n" the newline is still waiting, so the first getline reads "".
    istringstream mixed("7\nhello world\n");
    int n;
    string rest;
    mixed >> n;
    getline(mixed, rest);
    assert(n == 7 && rest == "");          // surprise: an empty line!
    getline(mixed, rest);
    assert(rest == "hello world");

    // The fix: skip the leftover whitespace with ">> ws" before getline.
    istringstream fixedInput("7\nhello world\n");
    fixedInput >> n >> ws;
    getline(fixedInput, rest);
    assert(rest == "hello world");

    // ---------------- 2. Writing output ----------------
    ostringstream out;                      // works exactly like cout
    out << a << " + " << b << " = " << a + b << '\n';
    assert(out.str() == "3 + 4 = 7\n");

    ostringstream d1;
    d1 << fixed << setprecision(2) << 3.14159;
    assert(d1.str() == "3.14");
    ostringstream d2;
    d2 << fixed << setprecision(3) << 2.0 / 3;
    assert(d2.str() == "0.667");            // rounded, not cut

    // ---------------- 3. Ranges of types ----------------
    assert(INT_MAX == 2147483647);                      // about 2 * 10^9
    assert(LLONG_MAX == 9223372036854775807LL);         // about 9 * 10^18
    assert(sizeof(int) == 4 && sizeof(long long) == 8); // bytes

    // ---------------- 4. Overflow ----------------
    // 100000 * 100000 = 10^10 does NOT fit in int.
    // Writing  int r = big * big;  is a bug (undefined behaviour), so we never do it.
    // The safe way: turn one side into long long BEFORE multiplying.
    int big = 100000;
    long long right = 1LL * big * big;
    assert(right == 10000000000LL);
    assert(right > INT_MAX);                // proof that int was too small

    // Sum 1 + 2 + ... + n for n = 100000 is 5000050000 (> INT_MAX).
    long long nn = 100000;
    assert(nn * (nn + 1) / 2 == 5000050000LL);

    // Unsigned numbers "wrap around" instead.
    unsigned int u = UINT_MAX;
    u = u + 1;
    assert(u == 0u);

    // A famous trap: size() is unsigned, so empty.size() - 1 is a HUGE number, not -1.
    vector<int> empty;
    assert(empty.size() - 1 == SIZE_MAX);

    // ---------------- 5. Integer division and % ----------------
    assert(7 / 2 == 3);           // the fraction is thrown away
    assert(-7 / 2 == -3);         // rounds toward zero, not down
    assert(7 % 3 == 1);
    assert(-7 % 3 == -1);         // the sign follows the left number
    int m = -7, k = 3;
    assert(((m % k) + k) % k == 2);   // how to get a "math" remainder 0..k-1
    assert(7.0 / 2 == 3.5);       // one double makes the whole division a double

    // Ceiling division for positive numbers: (p + q - 1) / q
    int p = 7, q = 2;
    assert((p + q - 1) / q == 4); // ceil(7 / 2) = 4
    p = 6;
    assert((p + q - 1) / q == 3); // ceil(6 / 2) = 3

    // ---------------- 6. Doubles are not exact ----------------
    double s = 0.1 + 0.2;
    assert(s != 0.3);                 // really! s is 0.30000000000000004
    assert(fabs(s - 0.3) < 1e-9);     // compare doubles with a small tolerance
    assert((int)3.99 == 3);           // casting cuts, it does not round
    assert((int)-3.99 == -3);
    assert(llround(2.4) == 2 && llround(2.5) == 3);

    // ---------------- 7. Characters are small numbers ----------------
    char c = 'a';
    assert(c == 97);
    assert('A' == 65 && '0' == 48);
    assert(char(c + 2) == 'c');
    assert('7' - '0' == 7);           // digit character -> its number value
    assert(char('d' - 'a' + 'A') == 'D');  // lowercase -> uppercase by hand
    assert(toupper('q') == 'Q');

    bool flag = true;
    assert(flag == 1);                // true is 1, false is 0

    cout << "01-io-and-types: OK\n";
    return 0;
}
