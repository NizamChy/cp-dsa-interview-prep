/*
 * Problem : Area of a Circle (Sheet 1 E)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/E
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : pi * R^2 printed with 9 decimals.
 * Time    : O(1)
 * Tags    : math, io
 */
#include<bits/stdc++.h>
#include<iomanip>
using namespace std;
int main()
{
    cout << fixed <<setprecision(9);
    double R,area,pi;
    cin >> R;

    pi = 3.141592653;
    area = pi * (R*R);

    cout<< area;
}
