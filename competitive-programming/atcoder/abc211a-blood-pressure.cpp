/*
 * Problem : Blood Pressure (ABC211 A)
 * Link    : https://atcoder.jp/contests/abc211/tasks/abc211_a
 * Source  : AtCoder ABC 211 (was URI-beginner-sheet/At_A.cpp)
 * Idea    : C = (A - B) / 3 + B in floating point.
 * Time    : O(1)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b;
    cin>>a>>b;
    double c =(double(a-b)/3)+b;
    cout<<c;
}
