/*
 * Problem : Prime Factors (Sheet 6 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223338/problem/J
 * Source  : Assiut newcomers Sheet #6 (math and geometry)
 * Idea    : Trial division: divide out each i while it divides N; whatever remains above 1 is a last prime.
 * Time    : O(sqrt(n))
 * Tags    : math, number theory, factorization
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    vector<pair<long long, int>> f;
    for (long long i = 2; i * i <= n; i++) {
        int c = 0;
        while (n % i == 0) n /= i, c++;
        if (c) f.push_back({i, c});
    }
    if (n > 1) f.push_back({n, 1});

    for (size_t i = 0; i < f.size(); i++) {
        if (i) cout << "*";
        cout << "(" << f[i].first << "^" << f[i].second << ")";
    }
    cout << "\n";
}
