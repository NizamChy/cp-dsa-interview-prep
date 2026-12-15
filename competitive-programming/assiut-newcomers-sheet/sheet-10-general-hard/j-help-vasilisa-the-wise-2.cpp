/*
 * Problem : Help Vasilisa the Wise 2 (Sheet 10 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223340/problem/J
 * Source  : Assiut newcomers Sheet #10 (general hard)
 * Idea    : The grid is  a b / c d. Brute force all distinct a, b, c, d in 1..9 and check the
 *           six sums (rows, columns, main diagonal a+d, side diagonal b+c).
 * Time    : O(9^4)
 * Tags    : brute force
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r1, r2, c1, c2, d1, d2;
    cin >> r1 >> r2 >> c1 >> c2 >> d1 >> d2;
    for (int a = 1; a <= 9; a++)
        for (int b = 1; b <= 9; b++)
            for (int c = 1; c <= 9; c++)
                for (int d = 1; d <= 9; d++) {
                    set<int> distinct = {a, b, c, d};
                    if (distinct.size() < 4) continue;
                    if (a + b == r1 && c + d == r2 && a + c == c1 && b + d == c2 &&
                        a + d == d1 && b + c == d2) {
                        cout << a << ' ' << b << '\n' << c << ' ' << d << '\n';
                        return 0;
                    }
                }
    cout << -1 << '\n';
    return 0;
}
