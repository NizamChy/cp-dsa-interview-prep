/*
 * Problem : Balance (AtCoder ABC129 B)
 * Link    : https://atcoder.jp/contests/abc129/tasks/abc129_b
 * Source  : Bootcamp contest 2 (C_2), problem E
 * Idea    : Prefix sums; minimise abs(prefix - (total - prefix)).
 * Time    : O(n)
 * Tags    : prefix sums
 */
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int N;
    cin >> N;
    int a[N];
    int sum = 0;

    for (int i = 0; i < N; i++)
    {
        cin >> a[i];
        sum += a[i];
    }

    int mini = sum;
    int sum1 = 0;
    for (int i = 0; i < N; i++)
    {
        sum1 += a[i];
        mini = min(mini, abs(sum1 - (sum - sum1)));
    }

    cout << mini << endl;

}
