/*
 * Template : Contest skeleton (fast IO, multi-testcase loop, debug macro)
 *
 * Usage    : Copy this file as the starting point of every contest problem.
 *            - Fast IO: ios::sync_with_stdio(false) + cin.tie(nullptr). Do NOT mix with printf/scanf.
 *            - Use '\n' instead of endl (endl flushes and is slow).
 *            - Multi-testcase: read t, then call solve() t times.
 *            - dbg(x, y, ...) prints "[x, y] = 1, 2" to stderr only when compiled with -DLOCAL,
 *              so it is safe to leave dbg() calls in a submission.
 *              Local build : g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL a.cpp -o a
 *            - solve() takes the streams as parameters so it can be self-tested here;
 *              in a contest just call solve(cin, cout).
 *
 * Demo     : "sum of an array" for several test cases, fed from a string instead of stdin
 *            (CI runs this file, and cp-templates files never read stdin).
 * Complexity: O(total input size).
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

#ifdef LOCAL
template <class T> void dbg_out(const T& x) { cerr << x << '\n'; }
template <class T, class... R> void dbg_out(const T& x, const R&... rest) {
    cerr << x << ", ";
    dbg_out(rest...);
}
#define dbg(...) (cerr << "[" << #__VA_ARGS__ << "] = ", dbg_out(__VA_ARGS__))
#else
#define dbg(...) ((void)0)
#endif

const ll INF64 = (ll)4e18;
const int INF32 = (int)1e9;

void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<ll> a(n);
    for (auto& x : a) in >> x;
    ll s = accumulate(all(a), 0LL);
    dbg(n, s);
    out << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // In a contest replace the next block with:
    //   int t = 1; cin >> t; while (t--) solve(cin, cout);
    istringstream in("3\n3\n1 2 3\n1\n-5\n2\n1000000000 1000000000\n");
    ostringstream out;
    int t = 1;
    in >> t;
    while (t--) solve(in, out);

    assert(out.str() == "6\n-5\n2000000000\n");
    assert(INF64 > 0 && INF32 > 0);
    cout << "00-contest-template: OK\n";
    return 0;
}
